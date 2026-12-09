# aclSetDynamicInputTensorAddr

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:21:32.039Z pushedAt=2026-12-01T08:17:17.081Z nl=2 -->

## Function

After aclOpExecutor reuse is enabled by the [aclSetAclOpExecutorRepeatable](aclSetAclOpExecutorRepeatable.md) call, if the input device memory address changes, the device memory address recorded in the input aclTensorList needs to be updated.

## Prototype

```cpp
aclnnStatus aclSetDynamicInputTensorAddr(aclOpExecutor *executor, size_t irIndex, const size_t relativeIndex, aclTensorList *tensors, void *addr)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| executor | Input | aclOpExecutor set to the reusable state. |
| irIndex | Input | Index of aclTensorList to be updated in the operator IR prototype definition, starting from 0. |
| relativeIndex | Input | Index of aclTensor to be updated in aclTensorList. If aclTensorList has N tensors, the value range is [0, N – 1]. |
| tensors | Input | aclTensorList pointer to be updated. |
| addr | Input | Device storage address to be updated to the specified aclTensor. The address must be 32-byte aligned. Otherwise, an undefined error may occur. |

## Return Values

0: success; others: failure. For the return code list, see [Common API Return Codes](public_interface_return_code.md).

Possible causes:

- If error code 561103 is returned, `executor` or `tensors` is a null pointer.
- Error code 161002:
  - `relativeIndex` \>= Number of tensors in `tensors`.
  - `irIndex` \>= Number of input parameters in the operator prototype.
  <!-- npu="950" id1 -->
  - Ascend 950PR&950DT products: When PCIe through is enabled and the new device storage address and the original device storage address belong to different address spaces (PCIe addresses and non-PCIe addresses refresh each other), the refresh is intercepted.
  <!-- end id1 -->

## Constraints

<!-- npu="950" id2 -->
- Ascend 950PR&950DT products: When PCIe through is enabled, the new device storage address and the original device storage address must belong to the same address space. A PCIe address can only be refreshed to a PCIe address, and a non-PCIe address can only be refreshed to a non-PCIe address. If the two address spaces refresh each other, the API intercepts the operation and returns error code 161002.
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
aclTensor *output = aclCreateTensor(shape.data(), shape.size(), aclDataType::ACL_FLOAT,
nullptr, 0, aclFormat::ACL_FORMAT_ND, shape.data(), shape.size(), nullptr);
aclTensor *list[] = {tensor1, tensor2};
auto tensorList = aclCreateTensorList(list, 2);
uint64_t workspaceSize = 0;
aclOpExecutor *executor;
// The AddCustom operator has two inputs (aclTensorList and aclTensor) and one output (aclTensor).
// Call the first-phase API.
aclnnAddCustomGetWorkspaceSize(tensorList, tensor3, output, &workspaceSize, &executor);
// Set the executor to reusable.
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
