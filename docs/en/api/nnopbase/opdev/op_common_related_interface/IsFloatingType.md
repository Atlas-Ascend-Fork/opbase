# IsFloatingType

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:37:24.421Z pushedAt=2026-12-01T08:17:17.423Z nl=2 -->

**Note: This API will be deprecated in future releases. Use the latest [IsFloatingType](../data_type_utils/IsFloatingType.md) API instead.**

## Function

Checks if the input data type is `floating-point`, including `Float64` (`Double`), `Float32` (`Float`), `BFloat16`, and `Float16`.

## Prototype

```cpp
bool IsFloatingType(const ge::DataType type)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| type | Input | Input data type. |

## Return Values

If the data type is `floating-point`, **true** is returned. Otherwise, **false** is returned.

## Constraints

None

## Examples

```cpp
// Return if dtype is not a floating-point type.
void Func(const DataType dtype) {
    if (!IsFloatingType(dtype)) {
        return;
    }
}
```
