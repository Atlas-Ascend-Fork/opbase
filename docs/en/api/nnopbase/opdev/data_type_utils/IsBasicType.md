# IsBasicType

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:31:02.048Z pushedAt=2026-12-01T08:17:17.279Z nl=2 -->

## Function

Determines whether the input data type is the basic type, including DT_COMPLEX128, DT_COMPLEX64, DT_DOUBLE, DT_FLOAT, DT_FLOAT16, DT_INT16, DT_INT32, DT_INT64, DT_INT8, DT_QINT16, DT_QINT32, DT_QINT8, DT_QUINT16, DT_QUINT8, DT_UINT16, DT_UINT32, DT_UINT64, DT_UINT8, DT_BF16.

## Prototype

```cpp
bool IsBasicType(const DataType dtype)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| dtype | Input | Input data type. |

## Return Values

If the input data type is a basic type, true is returned. Otherwise, false is returned.

## Constraints

None

## Examples

```cpp
// Return if dtype is not the basic type.
void Func(const DataType dtype) {
    if (!IsBasicType(dtype)) {
        return;
    }
}
```
