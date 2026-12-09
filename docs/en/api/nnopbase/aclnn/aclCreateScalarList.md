# aclCreateScalarList

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:17:38.828Z pushedAt=2026-12-01T08:17:17.007Z nl=2 -->

## Function

Creates an aclScalarList object as the input parameter for single-operator API execution.

aclScalarList is a framework-defined list structure used to manage and store multiple scalars. You can use it without learning about its internal implementation.

## Prototype

```cpp
aclScalarList *aclCreateScalarList(const aclScalar *const *value, uint64_t size)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| value | Input | Pointer to the start address of the aclScalar pointer array. The aclScalar pointers in the array are copied to the aclScalarList in order. |
| size | Input | Length of the scalar list. The value is a non-negative integer. If the value is 0, an empty list is created. |

## Return Values

Success: the created aclScalarList; failure: nullptr.

## Constraints

- Before calling this API, call [aclCreateScalar](aclCreateScalar.md) to create an aclScalar.
- This API must be used together with [aclDestroyScalarList](aclDestroyScalarList.md). They are used to create and destroy the aclScalarList, respectively.
- You can call the [aclGetScalarListSize](aclGetScalarListSize.md) API to obtain the size of the aclScalarList.

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Create the alpha1 aclScalar.
float alpha1Value = 1.2f;
aclScalar *alpha1 = aclCreateScalar(&alpha1Value, aclDataType::ACL_FLOAT);
// Create the alpha2 aclScalar.
float alpha2Value = 2.2f;
aclScalar *alpha2 = aclCreateScalar(&alpha2Value, aclDataType::ACL_FLOAT);
// Create the aclScalarList.
std::vector<aclScalar *> tempscalar{alpha1, alpha2};
aclScalarList *scalarlist = aclCreateScalarList(tempscalar.data(), tempscalar.size());
...
// Use aclScalarList as the input parameter for executing the single-operator API.
auto ret = aclxxXxxGetWorkspaceSize(srcTensor, scalarlist, ..., outTensor, ..., &workspaceSize, &executor);
ret = aclxxXxx(...);
...
// Destroy the aclScalarList.
ret = aclDestroyScalarList(scalarlist);
```
