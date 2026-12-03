# IsNumberType

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:31:40.529Z pushedAt=2026-12-01T08:17:17.292Z nl=2 -->

## Function

Determines whether the input data type is a numeric type, including DT_COMPLEX128, DT_COMPLEX64, DT_DOUBLE, DT_FLOAT, DT_FLOAT16, DT_INT16, DT_INT32, DT_INT64, DT_INT8, DT_QINT32, DT_QINT8, DT_QUINT8, DT_UINT16, DT_UINT32, DT_UINT64, DT_UINT8, DT_BF16, DT_HIFLOAT8, DT_FLOAT8_E5M2, DT_FLOAT8_E4M3FN, DT_FLOAT8_E8M0, DT_FLOAT6_E3M2, DT_FLOAT6_E2M3, DT_FLOAT4_E2M1, DT_FLOAT4_E1M2, DT_HIFLOAT4, and DT_HIFLOAT4_SCALE.

## Prototype

```cpp
bool IsNumberType(const DataType dtype)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| dtype | Input | Input data type. |

## Return Values

If the input data type is numeric, **true** is returned. Otherwise, **false** is returned.

## Constraints

None

## Examples

```cpp
// Return if dtype is not a numeric type.
void Func(const DataType dtype) {
    if (!IsNumberType(dtype)) {
        return;
    }
}
```
