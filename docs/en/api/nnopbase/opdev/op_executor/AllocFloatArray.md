# AllocFloatArray

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:38:36.479Z pushedAt=2026-12-01T08:17:17.449Z nl=2 -->

## Function

This function is a member function of the aclOpExecutor class. It allocates an aclFloatArray and initializes it with the values in the specified memory.

## Prototype

```cpp
aclFloatArray *AllocFloatArray(const float *value, uint64_t size)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| value | Input | Source data, which is used to initialize `aclFloatArray`. |
| size | Input | Number of elements in the source data. |

## Return Values

Success: allocated `aclFloatArray`. Failure: nullptr.

## Constraints

The input pointer cannot be null.

## Examples

```cpp
// Allocate an aclFloatArray with a length of 10.
void Func(aclOpExecutor *executor) {
    constexpr uint64_t arrayLen = 10;
    float myArray[arrayLen] = {};
    aclFloatArray *array = executor->AllocFloatArray(myArray, arrayLen);
}
```
