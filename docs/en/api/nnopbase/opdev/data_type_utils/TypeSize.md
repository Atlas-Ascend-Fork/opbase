# TypeSize

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:32:32.816Z pushedAt=2026-12-01T08:17:17.309Z nl=2 -->

## Function

Calculates the size in bytes of a single element of the input data type. For a data type smaller than one byte, adds 1000 to the base bit size. For example, DT_INT4 returns 1004, indicating that a single element occupies 4 bits.

## Prototype

```cpp
size_t TypeSize(DataType dataType)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| dataType | Input | Input data type used to calculate the size of a single element of this data type. |

## Return Values

Returns the size of a single element of the input data type.

## Constraints

None

## Examples

```cpp
// Obtain the size of a single element of dataType.
void Func(const DataType dataType) {
    size_t size = TypeSize(dataType);
}
```
