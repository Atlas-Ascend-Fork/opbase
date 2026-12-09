# aclCreateIntArray

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:17:08.297Z pushedAt=2026-12-01T08:17:16.999Z nl=2 -->

## Function

Creates an aclIntArray object as the input parameter for single-operator API execution.

aclIntArray is an array structure defined by the framework for managing and storing integer data. You do not need to focus on its internal implementation and can use it directly.

## Prototype

```cpp
aclIntArray *aclCreateIntArray(const int64_t *value, uint64_t size)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| value | Input | Int64_t pointer on the host. The value it points to will be copied to the aclIntArray. |
| size | Input | Length of the integer array. The value is a non-negative integer. When it is 0, an empty array is created. |

## Return Values

Success: the created aclIntArray; failure: nullptr.

## Constraints

- This API must be used together with [aclDestroyIntArray](aclDestroyIntArray.md). They are used to create and destroy the aclIntArray, respectively.
- You can call the [aclGetIntArraySize](aclGetIntArraySize.md) API to obtain the size of the aclIntArray.

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Create aclIntArray.
std::vector<int64_t> sizeData = {1, 1, 2, 3};
aclIntArray *size = aclCreateIntArray(sizeData.data(), sizeData.size());
...
// Use aclIntArray as input parameters for executing the single-operator API.
auto ret = aclxxXxxGetWorkspaceSize(srcTensor, size, ..., outTensor, ..., &workspaceSize, &executor);
ret = aclxxXxx(...);
...
// Destroy aclIntArray.
ret = aclDestroyIntArray(size);
```
