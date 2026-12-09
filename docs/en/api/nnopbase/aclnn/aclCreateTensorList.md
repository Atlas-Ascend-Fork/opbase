# aclCreateTensorList

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:19:39.711Z pushedAt=2026-12-01T08:17:17.046Z nl=2 -->

## Function

Creates an aclTensorList object as the input parameter for single-operator API execution.

aclTensorList is a framework-defined list structure used to manage and store multiple tensors. You can use it without learning about its internal implementation.

## Prototype

```cpp
aclTensorList *aclCreateTensorList(const aclTensor *const *value, uint64_t size)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| value | Input | Pointer array of the aclTensor type. The values it points to are assigned to aclTensorList. |
| size | Input | Length of the tensor list. The value is a non-negative integer. When it is 0, an empty list is created. |

## Return Values

Success: the created aclTensorList; failure: nullptr.

## Constraints

- Before calling this API, call [aclCreateTensor](aclCreateTensor.md) to create an aclTensor.
- This API must be used together with [aclDestroyTensorList](aclDestroyTensorList.md). They are used to create and destroy the aclTensorList, respectively.
- You can call the [aclGetTensorListSize](aclGetTensorListSize.md) API to obtain the size of the aclTensorList.
- The following APIs can be called to update the device memory addresses recorded in the input/output aclTensorList:
  - [aclSetDynamicInputTensorAddr](aclSetDynamicInputTensorAddr.md)
  - [aclSetDynamicOutputTensorAddr](aclSetDynamicOutputTensorAddr.md)
  - [aclSetDynamicTensorAddr](aclSetDynamicTensorAddr.md)

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Create aclTensor: input1, input2.
std::vector<int64_t> shape = {1, 2, 3};
aclTensor *input1 = aclCreateTensor(shape.data(), shape.size(), aclDataType::ACL_FLOAT,
nullptr, 0, aclFormat::ACL_FORMAT_ND, shape.data(), shape.size(), nullptr);
aclTensor *input2 = aclCreateTensor(shape.data(), shape.size(), aclDataType::ACL_FLOAT,
nullptr, 0, aclFormat::ACL_FORMAT_ND, shape.data(), shape.size(), nullptr);
// Create aclTensorList.
std::vector<aclTensor *> tmp{input1, input2};
aclTensorList* tensorList = aclCreateTensorList(tmp.data(), tmp.size());
// Check whether the return value is nullptr in actual use and stop the subsequent steps if it is nullptr.
// Use aclTensorList as the input parameters for executing the single-operator API.
auto ret = aclxxXxxGetWorkspaceSize(srcTensor, tensorList, ..., outTensor, ..., &workspaceSize, &executor);
ret = aclxxXxx(...);
...
// Destroy aclTensorList.
ret = aclDestroyTensorList(tensorList);
```
