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

`true`: cast successfully; `false`: otherwise.

## Constraints

None

## Examples

```cpp
// Check whether dtype can be cast to int8. If not, return early.
void Func(const ge::DataType dtype) {
    if (!CanCast(dtype, DT_INT8)) {
        return;
    }
    // Perform the subsequent operator computation logic.
}
```
