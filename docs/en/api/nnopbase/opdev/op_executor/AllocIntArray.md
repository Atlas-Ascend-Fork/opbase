# AllocIntArray

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:40:19.816Z pushedAt=2026-12-01T08:17:17.480Z nl=2 -->

## Function

This function is a member function of the aclOpExecutor class. It allocates an aclIntArray and initializes it with the values in the specified memory.

## Prototype

```cpp
aclIntArray *AllocIntArray(const int64_t *value, uint64_t size)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| value | Input | Source data, which is used to initialize `aclIntArray`. |
| size | Input | Number of elements in the source data. |

## Return Values

Success: allocated `aclIntArray`. Failure: nullptr.

## Constraints

The input pointer cannot be null.

## Examples

```cpp
// Allocate an aclIntArray with a length of 10.
void Func(aclOpExecutor *executor) {
    constexpr uint64_t arrayLen = 10;
    int64_t myArray[arrayLen] = {};
    aclIntArray *array = executor->AllocIntArray(myArray, arrayLen);
}
```
