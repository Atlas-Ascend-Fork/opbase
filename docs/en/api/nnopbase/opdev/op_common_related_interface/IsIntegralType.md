# IsIntegralType

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:37:44.506Z pushedAt=2026-12-01T08:17:17.426Z nl=2 -->

**Note: This API will be deprecated in future releases. Use the latest [IsIntegralType](../data_type_utils/IsIntegralType.md) API instead.**

## Function

Checks if the input data type is `integer`, including `Int8`, `Int16`, `Int32`, `Int64`, `Uint8`, `Uint16`, `Uint32`, and `Uint64`.

## Prototype

```cpp
bool IsIntegralType(const ge::DataType type)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| type | Input | Input data type. |

## Return Values

If the data type is `integer`, **true** is returned. Otherwise, **false** is returned.

## Constraints

None

## Examples

```cpp
// Return if dtype is not an integer type.
void Func(const ge::DataType type) {
    if (!IsIntegralType(type)) {
        return;
    }
}
```
