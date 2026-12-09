# REGISTER\_AICPU\_WORKSPACE\_TILING

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:28:02.738Z pushedAt=2026-12-01T08:17:17.217Z nl=2 -->

## Function

Registers the Tiling function of an AICPU operator to calculate the workspace size required for intermediate computation in the kernel in advance, so that the kernel can use preallocated device memory to complete intermediate computation.

The workspace usage flow is as follows:

1. After the first phase selects the AICPU execution path, if the workspace parameter is not explicitly provided, the framework calls the registered Tiling function when creating the operator execution task. It calculates the workspace size required by the operator and includes it in the total workspace size returned by the first-phase API.
2. The caller allocates device memory based on the total size returned by the first phase and passes it in when calling the second-phase API. The framework passes the workspace address and original length planned for the operator to the kernel.
3. The kernel obtains the workspace address and size from the context, and stores intermediate results or temporary buffers according to the layout specified by the Tiling function. This avoids allocating additional device memory during intermediate computation.

The operator developer must implement the Tiling function and the kernel together. The registration macro itself does not execute the Tiling function, does not allocate device memory, and does not replace the existing memory allocation code in the kernel.

## Prototype

Include the header file `opdev/aicpu/aicpu_task.h` when using it. On the host, link the `nnopbase` library that supports this API.

```cpp
REGISTER_AICPU_WORKSPACE_TILING(OP_NAME, tilingFunc)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| OP_NAME | Input | Operator type identifier, for example, MyOp. The macro converts it to a string. The name must be consistent with the operator type name used when creating the AICPU execution task. |
| tilingFunc | Input | Tiling function implemented on the host, of type AicpuWorkspaceTilingFunc. It calculates the workspace size required for intermediate computation in the kernel based on the description information of inputs and outputs and the attributes. |

The Tiling function type is defined as follows:

```cpp
namespace op::internal {
using AicpuWorkspaceTilingFunc = aclnnStatus (*)(OpArgList& inputs, OpArgList& outputs, OpArgList& attrs,
                                                 uint64_t& workspaceSize);
}
```

**Table 1**  Tiling function parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| inputs | Input | Parameters input by the current operator through OP_INPUT. Used to obtain the description information of inputs, such as shape and data type. |
| outputs | Input | Parameters input by the current operator through OP_OUTPUT. Used to obtain the description information of outputs. |
| attrs | Input | Attributes input by the current operator through OP_ATTR. The order is consistent with that when creating the execution task of the operator. |
| workspaceSize | Output | Original length of the workspace required for intermediate computation in the kernel of the current operator, in bytes. Must be assigned before a successful return. `0` means no additional workspace is required. This value does not include the memory requirements of other operators in the entire graph. |

The Tiling function returns `ACLNN_SUCCESS` on success. On failure, it returns the corresponding error code. The framework stops creating the execution task of the operator and returns the error to the caller.

When the Tiling function returns a positive number, the framework generates the workspace tensor description and includes it in memory planning. At this point, the actual device memory has not yet been allocated. The total size of the entire graph returned by [GetWorkspaceSize](../op_executor/GetWorkspaceSize.md) also includes other intermediate tensors, alignment, and AICPU runtime parameter cache. The kernel receives the original workspace length of the current operator.

The operator creates the execution task through [ADD_TO_LAUNCHER_LIST_AICPU](ADD_TO_LAUNCHER_LIST_AICPU.md). If the workspace parameter is explicitly provided through [OP_WORKSPACE](OP_WORKSPACE.md), the framework skips the Tiling function. The parameter must be a single DT_UINT8 workspace tensor managed by the executor, with an original length greater than 0.

## Return Values

None. This macro is used to generate a registration declaration and is not used as an expression.

## Constraints

**Registration requirements**

- Use this macro in the namespace scope of the host code, and complete registration before the execution task of the operator is created for the first time. Do not register repeatedly on every L0 call.
- For duplicate registration of the same operator name, the first Tiling function is retained. The dynamic library containing the function must remain loaded during the possible call period.

**Tiling function requirements**

- Read only the description information and attributes available in the first phase. Do not read device computation results that are not yet ready. Do not modify input parameters or save parameter references. Do not allocate device memory. The function should be reentrant and must not depend on the number of calls.
- `workspaceSize` must cover all temporary device memory required for intermediate computation in the kernel, and must not exceed the maximum value of `int64_t`. When calculating the size, validate overflow before addition and multiplication.

**Kernel requirements**

- The memory layout and size must be consistent with the Tiling function. Access must not go out of bounds. Intermediate computation uses the input workspace. Do not allocate additional device memory for this part of the computation.

## Examples

Implement and register the Tiling function on the host:

```cpp
#include "opdev/aicpu/aicpu_task.h"

namespace {
aclnnStatus MyOpWorkspaceTiling(op::OpArgList&, op::OpArgList&, op::OpArgList&, uint64_t& workspaceSize)
{
    // Fixed requirement of the example operator. The actual operator should compute the real requirement based on inputs and attributes.
    constexpr uint64_t kExampleWorkspaceBytes = 32U;
    workspaceSize = kExampleWorkspaceBytes;
    return ACLNN_SUCCESS;
}

REGISTER_AICPU_WORKSPACE_TILING(MyOp, MyOpWorkspaceTiling);
}
```

This example assumes that the intermediate computation of the MyOp kernel requires 32 bytes of temporary memory, and the Tiling function sets `workspaceSize` to 32. The operator type name used by the L0 API should be `MyOp`.

When L0 does not explicitly provide the workspace parameter, the framework calls this Tiling function and includes the 32-byte requirement in the memory planning of the first phase. The caller allocates device memory based on the total workspace size returned by the first phase and passes it into the second-phase API. The framework passes the workspace address planned for MyOp and the original length of 32 bytes to the kernel. The MyOp kernel obtains this workspace from the context and uses it to complete intermediate computation, without allocating these 32 bytes of temporary device memory again in the kernel.

In the `Compute` method of the kernel, call `aicpu::CpuKernelUtils::GetWorkspaceInfo(ctx, workspaceSize, workspaceAddr)` to obtain the workspace information. The second parameter outputs the size, in bytes. The third parameter outputs the device address. The following example only shows obtaining and validation. The computation logic of the actual operator should use the memory within this address range after validation.

```cpp
#include "cpu_kernel.h"
#include "cpu_kernel_utils.h"
#include "status.h"

class MyOpCpuKernel : public aicpu::CpuKernel {
public:
    uint32_t Compute(aicpu::CpuKernelContext& ctx) override
    {
        uint64_t workspaceSize = 0U;
        uint64_t workspaceAddr = 0U;
        aicpu::CpuKernelUtils::GetWorkspaceInfo(ctx, workspaceSize, workspaceAddr);

        // Consistent with the temporary memory requirement specified by the Host-side Tiling function.
        constexpr uint64_t kRequiredWorkspaceBytes = 32U;
        if (workspaceAddr == 0U || workspaceSize < kRequiredWorkspaceBytes) {
            return aicpu::KERNEL_STATUS_PARAM_INVALID;
        }

        // Complete intermediate computation within the range starting at workspaceAddr with a length of workspaceSize bytes.
        return aicpu::KERNEL_STATUS_OK;
    }
};
```

In a normal call of this example, `workspaceSize` should be 32, and `workspaceAddr` is the device address planned for MyOp by the framework. The kernel uses this memory only in the current call. It must not release it or save it for use in subsequent calls.
