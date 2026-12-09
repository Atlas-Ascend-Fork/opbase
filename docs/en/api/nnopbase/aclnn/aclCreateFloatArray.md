# aclCreateFloatArray

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:17:08.119Z pushedAt=2026-12-01T08:17:17.009Z nl=2 -->

## Function

Creates an aclFloatArray object as the input parameter for single-operator API execution.

aclFloatArray is a framework-defined array structure used to manage and store floating-point data. You can use it without learning about its internal implementation.

## Prototype

```cpp
aclFloatArray *aclCreateFloatArray(const float *value, uint64_t size)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| value | Input | Float pointer on the host. Its value will be copied to the aclFloatArray. |
| size | Input | Length of the floating-point array. The value is a non-negative integer. When it is 0, an empty array is created. |

## Return Values

Success: the created aclFloatArray; failure: nullptr.

## Constraints

- This API must be used together with [aclDestroyFloatArray](aclDestroyFloatArray.md). They are used to create and destroy the aclFloatArray, respectively.
- You can call the [aclGetFloatArraySize](aclGetFloatArraySize.md) API to obtain the size of the aclFloatArray.

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Create aclFloatArray.
std::vector<float> scalesData = {1.0, 1.0, 2.0, 2.0};
aclFloatArray *scales = aclCreateFloatArray(scalesData.data(), scalesData.size());
...
// Use aclFloatArray as input parameters for executing the single operator API.
auto ret = aclxxXxxGetWorkspaceSize(srcTensor, scales, ..., outTensor, ..., &workspaceSize, &executor);
ret = aclxxXxx(...);
...
// Destroy aclFloatArray.
ret = aclDestroyFloatArray(scales);
```
