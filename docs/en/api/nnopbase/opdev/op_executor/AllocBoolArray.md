# AllocBoolArray

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:38:26.477Z pushedAt=2026-12-01T08:17:17.446Z nl=2 -->

## Function

This function is a member function of the aclOpExecutor class. It allocates an aclBoolArray and initializes it with the values in the specified memory.

## Prototype

```cpp
aclBoolArray *AllocBoolArray(const bool *value, uint64_t size)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| value | Input | Source data, which is used to initialize `aclBoolArray`. |
| size | Input | Number of elements in the source data. |

## Return Values

Success: allocated `aclBoolArray`. Failure: `nullptr`.

## Constraints

The input pointer cannot be null.

## Examples

```cpp
// Allocate an aclBoolArray of length 10.
void Func(aclOpExecutor *executor) {
    constexpr uint64_t arrayLen = 10;
    bool myArray[arrayLen] = {};
    aclBoolArray *array = executor->AllocBoolArray(myArray, arrayLen);
}
```
