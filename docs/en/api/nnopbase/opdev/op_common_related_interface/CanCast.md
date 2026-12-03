# CanCast

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:37:01.587Z pushedAt=2026-12-01T08:17:17.413Z nl=2 -->

**Note: This API will be deprecated in future releases. Use the latest [CanCast](../data_type_utils/CanCast.md) API instead.**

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
// Return if dtype cannot be cast to int8.
void Func(const DataType dtype) {
    if (!CanCast(dtype, DT_INT8)) {
        return;
    }
}
```
