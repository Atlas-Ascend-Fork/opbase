# IsIntegralType (Including Bool)

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:37:44.891Z pushedAt=2026-12-01T08:17:17.431Z nl=2 -->

**Note: This API will be deprecated in future releases. Use the latest [IsIntegralType (Including bool)](../data_type_utils/IsIntegralType_bool.md) API instead.**

## Function

Checks if the input data type is `integer`, including `Int8`, `Int16`, `Int32`, `Int64`, `Uint8`, `Uint16`, `Uint32`, and `Uint64`.

If include\_bool is set to `true`, `bool` is also considered an integer type.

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
// Return when dtype is not an integer type. Note that bool is also an integer type.
void Func(const ge::DataType type) {
    if (!IsIntegralType(type, true)) {
        return;
    }
}
```
