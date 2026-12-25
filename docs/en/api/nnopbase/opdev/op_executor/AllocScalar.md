# AllocScalar

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:38:59.571Z pushedAt=2026-12-01T08:17:17.454Z nl=2 -->

## Function

This function is a member function of the aclOpExecutor class. It allocates an aclScalar object and assigns a value to it. Multiple overloaded functions are provided to support various data types.

## Prototype

```cpp
aclScalar *AllocScalar(const void *data, op::DataType dataType)
```

```cpp
aclScalar *AllocScalar(float value)
```

```cpp
aclScalar *AllocScalar(double value)
```

```cpp
aclScalar *AllocScalar(op::fp16_t value)
```

```cpp
aclScalar *AllocScalar(op::bfloat16 value)
```

```cpp
aclScalar *AllocScalar(int32_t value)
```

```cpp
aclScalar *AllocScalar(int64_t value)
```

```cpp
aclScalar *AllocScalar(int16_t value)
```

```cpp
aclScalar *AllocScalar(int8_t value)
```

```cpp
aclScalar *AllocScalar(uint32_t value)
```

```cpp
aclScalar *AllocScalar(uint64_t value)
```

```cpp
aclScalar *AllocScalar(uint16_t value)
```

```cpp
aclScalar *AllocScalar(uint8_t value)
```

```cpp
aclScalar *AllocScalar(bool value)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| data | Input | Pointer to the source data. |
| dataType | Input | Data type of the source data. |
| value | Input | Content of `aclScalar`. |

## Return Values

Success: allocated `aclScalar`. Failure: nullptr.

## Constraints

The input pointer cannot be null.

## Examples

```cpp
// Initialize an aclScalar object with a value of 5 and the int64 data type.
void Func(aclOpExecutor *executor) {
    int64_t val = 5;
    // Overload that deduces the data type from value
    aclScalar *scalar = executor->AllocScalar(val);
    // Overload that explicitly specifies the data type
    aclScalar *scalarWithDtype = executor->AllocScalar(&val, op::DataType::DT_INT64);
}
```
