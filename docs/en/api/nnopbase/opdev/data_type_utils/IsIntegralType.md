# IsIntegralType

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:31:30.525Z pushedAt=2026-12-01T08:17:17.289Z nl=2 -->

## Function

Determines whether the input data type is an integer type, including DT_INT8, DT_INT16, DT_INT32, DT_INT64, DT_UINT8, DT_UINT16, DT_UINT32, and DT_UINT64.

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
// Check whether dtype is an integer type. If not, return early.
void Func(const ge::DataType type) {
    if (!IsIntegralType(type)) {
        return;
    }
    // Execute the subsequent operator computation logic.
}
```
