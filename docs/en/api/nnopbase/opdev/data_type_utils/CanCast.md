# CanCast

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:30:38.222Z pushedAt=2026-12-01T08:17:17.272Z nl=2 -->

## Function

Checks whether a source type can be cast to a destination type.

## Prototype

```cpp
bool CanCast(const ge::DataType from, const ge::DataType to)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| from | Input | Source data type. |
| to | Input | Destination type. |

## Return Values

This function checks the types without converting any data. It returns `false` for the following conversions and `true` otherwise.

- From a complex type to a non-complex type.
- From a floating-point type to an integer type.
- From a non-Boolean type to a Boolean type.

For example, converting `DT_INT32` to `DT_INT8` returns `true` even if the source value is outside the range of the destination type.

## Constraints

None

## Examples

```cpp
// Check whether dtype can be cast to int8. If not, return early.
void Func(const ge::DataType dtype) {
    if (!CanCast(dtype, op::DataType::DT_INT8)) {
        return;
    }
    // Perform the subsequent operator computation logic.
}
```
