# aclSetAclOpExecutorRepeatable

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:21:31.722Z pushedAt=2026-12-01T08:17:17.086Z nl=2 -->

## Function

Enables aclOpExecutor to be reusable. If you want to reuse the existing aclOpExecutor, you must call this API immediately to enable the reuse after the first-phase API aclxxXxxGetWorkspaceSize is executed. Later, you can call the second-phase API aclxxXxx multiple times for operator execution.

aclOpExecutor is an operator executor defined by the framework. It serves as a container for executing operator computing. You can directly use it without learning about its internal implementation.

## Prototype

```cpp
aclnnStatus aclSetAclOpExecutorRepeatable(aclOpExecutor *executor)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| executor | Input | aclOpExecutor to be reused. |

## Return Values

0: success; others: failure. For the return code list, see [Common API Return Codes](public_interface_return_code.md).

Possible causes:

- If error code 561103 is returned, `executor` is a null pointer.

## Constraints

- Currently, operators that use AI CPU and AI Core compute units support aclOpExecutor reuse.
- When a single-operator API is called, aclOpExecutor reuse cannot be enabled in the following scenarios:

  - If L0 APIs related to host-to-device and device-to-device copy are used, such as CopyToNpu, CopyNpuToNpu, and CopyToNpuSync, aclOpExecutor cannot be reused.
  - If the L0 ViewCopy API is used and the source address is the same as the destination address, aclOpExecutor reuse is not supported. If inplaceFlag (4-parameter prototype) is used to declare an in-place use case when calling ViewCopy, the same address no longer affects aclOpExecutor reuse.

- When a single-operator API is called, a device tensor cannot be created in the operator API. Only external tensors can be used.
- aclOpExecutor that is set to the reusable state does not clear the executor resources after the second-phase API is executed. It needs to be used together with [aclDestroyAclOpExecutor](aclDestroyAclOpExecutor.md) to destroy the resources.

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Create aclTensor and aclTensorList for input and output.
std::vector<int64_t> shape = {1, 2, 3};
aclTensor *tensor1 = aclCreateTensor(shape.data(), shape.size(), aclDataType::ACL_FLOAT,
nullptr, 0, aclFormat::ACL_FORMAT_ND, shape.data(), shape.size(), nullptr);
aclTensor *tensor2 = aclCreateTensor(shape.data(), shape.size(), aclDataType::ACL_FLOAT,
nullptr, 0, aclFormat::ACL_FORMAT_ND, shape.data(), shape.size(), nullptr);
aclTensor *tensor3 = aclCreateTensor(shape.data(), shape.size(), aclDataType::ACL_FLOAT,
nullptr, 0, aclFormat::ACL_FORMAT_ND, shape.data(), shape.size(), nullptr);
aclTensor *output = aclCreateTensor(shape.data(), shape.size(), aclDataType::ACL_FLOAT,
nullptr, 0, aclFormat::ACL_FORMAT_ND, shape.data(), shape.size(), nullptr);
aclTensor *list[] = {tensor1, tensor2};
auto tensorList = aclCreateTensorList(list, 2);
uint64_t workspaceSize = 0;
aclOpExecutor *executor;
// The AddCustom operator has two inputs (aclTensorList and aclTensor) and one output (aclTensor).
// Call the first-phase API.
aclnnAddCustomGetWorkspaceSize(tensorList, tensor3, output, &workspaceSize, &executor);
// Set the executor as reusable.
aclSetAclOpExecutorRepeatable(executor);
// The example reuses one variable as a placeholder. In actual use, pass each tensor's own device memory address (32-byte aligned).
void *addr = nullptr;
aclSetDynamicInputTensorAddr(executor, 0, 0, tensorList, addr);   // Refresh the device address of the first aclTensor in the input tensorlist.
aclSetDynamicInputTensorAddr(executor, 0, 1, tensorList, addr);  // Refresh the device address of the second aclTensor in the input tensorlist.
...
// Call the second-phase API. workspace must be allocated according to workspaceSize, and stream is provided by the caller.
aclnnAddCustom(workspace, workspaceSize, executor, stream);
// Clean up the executor.
aclDestroyAclOpExecutor(executor);
```
