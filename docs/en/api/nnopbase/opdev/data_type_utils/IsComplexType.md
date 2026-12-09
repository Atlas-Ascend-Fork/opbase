# IsComplexType

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:31:08.188Z pushedAt=2026-12-01T08:17:17.281Z nl=2 -->

## Function

Determines whether the input data type is a complex type, including DT_COMPLEX32, DT_COMPLEX64, and DT_COMPLEX128.

## Prototype

```cpp
bool IsComplexType(const ge::DataType type)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| type | Input | Input data type. |

## Return Values

If the input data type is complex, **true** is returned. Otherwise, **false** is returned.

## Constraints

None

## Examples

```cpp
// Check whether dtype is a complex type. If not, return early.
void Func(const ge::DataType dtype) {
    if (!IsComplexType(dtype)) {
        return;
    }
    // Perform the subsequent operator computation logic.
}
```
