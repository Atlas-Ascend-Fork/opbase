# IsIntegralType (Including Bool)

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:31:28.340Z pushedAt=2026-12-01T08:17:17.287Z nl=2 -->

## Function

Determines whether the input data type is an integer type, including DT_INT8, DT_INT16, DT_INT32, DT_INT64, DT_UINT8, DT_UINT16, DT_UINT32, and DT_UINT64.

If include_bool is set to true, DT_BOOL is also considered an integer type.

## Prototype

```cpp
bool IsIntegralType(const ge::DataType type, const bool include_bool)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| type | Input | Input data type. |
| include_bool | Input | Whether to consider `bool` an `integer`. |

## Return Values

If the data type is `integer`, **true** is returned. Otherwise, **false** is returned.

## Constraints

None

## Examples

```cpp
// Check whether dtype is an integer type (including bool). Return early if not.
void Func(const ge::DataType type) {
    if (!IsIntegralType(type, true)) {
        return;
    }
    // Perform the subsequent operator computation logic.
}
```
