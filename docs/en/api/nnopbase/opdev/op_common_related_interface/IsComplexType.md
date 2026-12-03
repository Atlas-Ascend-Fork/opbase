# IsComplexType

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:37:22.773Z pushedAt=2026-12-01T08:17:17.421Z nl=2 -->

**Note: This API will be deprecated in future releases. Use the latest [IsComplexType](../data_type_utils/IsComplexType.md) API instead.**

## Function

Determines whether the input data type is a complex type, including Complex128, Complex64, and Complex32.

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
// Return if dtype is not a complex type.
void Func(const DataType dtype) {
    if (!IsComplexType(dtype)) {
        return;
    }
}
```
