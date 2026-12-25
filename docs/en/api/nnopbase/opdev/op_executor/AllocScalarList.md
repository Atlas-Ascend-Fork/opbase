# AllocScalarList

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:39:04.386Z pushedAt=2026-12-01T08:17:17.456Z nl=2 -->

## Function

This function is a member function of the aclOpExecutor class. It allocates an aclScalarList and specifies the aclScalar objects contained in it.

## Prototype

```cpp
aclScalarList *AllocScalarList(const aclScalar *const *scalars, uint64_t size)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| scalars | Input | Source data, which is used to initialize aclScalarList. |
| size | Input | Number of elements in the source data. |

## Return Values

Success: allocated aclScalarList object. Failure: nullptr.

## Constraints

The input pointer cannot be null.

## Examples

```cpp
// Initialize five aclScalar objects and assemble them into an aclScalarList.
void Func(aclOpExecutor *executor) {
    constexpr int64_t scalarNum = 5;
    std::vector<aclScalar *> scalars;
    for (int64_t i = 1; i <= scalarNum; i++) {
        aclScalar *scalar = executor->AllocScalar(i);
        scalars.push_back(scalar);
    }
    aclScalarList *scalarList = executor->AllocScalarList(scalars.data(), scalars.size());
}
```
