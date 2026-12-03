# aclCreateBoolArray

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:17:13.040Z pushedAt=2026-12-01T08:17:17.003Z nl=2 -->

## Function

Creates an aclBoolArray object as the input parameter for single-operator API execution.

aclBoolArray is a framework-defined array structure used to manage and store Boolean data. You can use it without learning about its internal implementation.

## Prototype

```cpp
aclBoolArray *aclCreateBoolArray(const bool *value, uint64_t size)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| value | Input | Bool pointer on the host. The value it points to will be copied to the aclBoolArray. |
| size | Input | Length of the Boolean array. The value is a non-negative integer. When it is 0, an empty array is created. |

## Return Values

Success: the created aclBoolArray; failure: nullptr.

## Constraints

- This API must be used together with [aclDestroyBoolArray](aclDestroyBoolArray.md). They are used to create and destroy the aclBoolArray, respectively.
- You can call [aclGetBoolArraySize](aclGetBoolArraySize.md) to obtain the size of the aclBoolArray.

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Create aclBoolArray.
bool maskData[] = {true, false};
aclBoolArray *mask = aclCreateBoolArray(maskData, sizeof(maskData) / sizeof(maskData[0]));
...
// Use aclBoolArray as input parameters for executing the single-operator API.
auto ret = aclxxXxxGetWorkspaceSize(srcTensor, mask, ..., outTensor, ..., &workspaceSize, &executor);
ret = aclxxXxx(...);
...
// Destroy aclBoolArray.
ret = aclDestroyBoolArray(mask);
```
