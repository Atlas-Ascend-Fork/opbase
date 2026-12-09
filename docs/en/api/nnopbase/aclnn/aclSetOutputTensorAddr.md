# aclSetOutputTensorAddr

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:22:10.943Z pushedAt=2026-12-01T08:17:17.092Z nl=2 -->

## Function

After aclOpExecutor reuse is enabled by the [aclSetAclOpExecutorRepeatable](aclSetAclOpExecutorRepeatable.md) call, if the output device memory address changes, the device memory address recorded in the output aclTensor needs to be updated.

## Prototype

```cpp
aclnnStatus aclSetOutputTensorAddr(aclOpExecutor *executor, const size_t index, aclTensor *tensor, void *addr)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| executor | Input | aclOpExecutor that is set to the reusable state. |
| index | Input | Index of the output aclTensor to be updated. The value range is [0, Total number of output tensors – 1]. |
| tensor | Input | Pointer to the aclTensor to be updated. |
| addr | Input | Device storage address to be updated into the specified aclTensor. The address must be 32-byte aligned. Otherwise, an undefined error may occur. |

## Return Values

0: success; others: failure. For the list of return codes, see [Common API Return Codes](public_interface_return_code.md).

Possible causes:

- If error code 561103 is returned, `executor` or `tensor` is a null pointer.
- Error code 161002:
  - The value of `index` is out of range.
  - The aclTensor passed when the first-phase API aclxxXxxGetWorkspaceSize is executed for the first time is nullptr. Refreshing the address is no longer supported.
  <!-- npu="950" id1 -->
  - Ascend 950PR&950DT products: If PCIe through is enabled on this product model and the new device storage address and the original device storage address belong to different address spaces (PCIe addresses and non-PCIe addresses refresh each other), the refresh is intercepted.
  <!-- end id1 -->

## Constraints

<!-- npu="950" id2 -->
- Ascend 950PR&950DT products: If PCIe through is enabled, the new device storage address and the original device storage address must belong to the same address space. A PCIe address can be refreshed only to a PCIe address, and a non-PCIe address can be refreshed only to a non-PCIe address. If the two address spaces refresh each other, the API intercepts the operation and returns error code 161002.
- PCIe through is a hardware capability of Ascend NPUs. It allows device-side operators to directly access host memory through the PCIe bus, eliminating data copy between host and device. This function supports only Ascend 950PR&950DT products.
<!-- end id2 -->

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Create the input and output aclTensor and aclTensorList.
std::vector<int64_t> shape = {1, 2, 3};
aclTensor *tensor1 = aclCreateTensor(shape.data(), shape.size(), aclDataType::ACL_FLOAT,
nullptr, 0, aclFormat::ACL_FORMAT_ND, shape.data(), shape.size(), nullptr);
aclTensor *tensor2 = aclCreateTensor(shape.data(), shape.size(), aclDataType::ACL_FLOAT,
nullptr, 0, aclFormat::ACL_FORMAT_ND, shape.data(), shape.size(), nullptr);
aclTensor *tensor3 = aclCreateTensor(shape.data(), shape.size(), aclDataType::ACL_FLOAT,
nullptr, 0, aclFormat::ACL_FORMAT_ND, shape.data(), shape.size(), nullptr);
aclTensor *tensor4 = aclCreateTensor(shape.data(), shape.size(), aclDataType::ACL_FLOAT,
nullptr, 0, aclFormat::ACL_FORMAT_ND, shape.data(), shape.size(), nullptr);
aclTensor *output = aclCreateTensor(shape.data(), shape.size(), aclDataType::ACL_FLOAT,
nullptr, 0, aclFormat::ACL_FORMAT_ND, shape.data(), shape.size(), nullptr);
aclTensor *list[] = {tensor3, tensor4};
auto tensorList = aclCreateTensorList(list, 2);
uint64_t workspaceSize = 0;
aclOpExecutor *executor;
// The AddCustom operator has two inputs (aclTensor) and two outputs (aclTensor and aclTensorList).
// Call the first-phase API.
aclnnAddCustomGetWorkspaceSize(tensor1, tensor2, output, tensorList, &workspaceSize, &executor);
// Set the executor to reusable.
aclSetAclOpExecutorRepeatable(executor);
// The example reuses one variable as a placeholder. In actual use, pass each tensor's own device memory address (32-byte aligned).
void *addr = nullptr;
aclSetOutputTensorAddr(executor, 0, output, addr);  // Refresh the device address of the output aclTensor.
aclSetOutputTensorAddr(executor, 1, tensor3, addr);  // Refresh the device address of the first aclTensor in the output tensorList.
aclSetOutputTensorAddr(executor, 2, tensor4, addr);  // Refresh the device address of the second aclTensor in the output tensorList.
...
// Call the second-phase API. workspace must be allocated according to workspaceSize, and stream is provided by the caller.
aclnnAddCustom(workspace, workspaceSize, executor, stream);
// Clean up the executor.
aclDestroyAclOpExecutor(executor);
```
