# SetIntData

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:29:44.822Z pushedAt=2026-12-01T08:17:17.254Z nl=2 -->

## Function

Initializes the tensor data by using a memory block of the int64\_t type for the host tensor allocated by `AllocHostTensor`.

## Prototype

```cpp
void SetIntData(const int64_t *value, uint64_t size, op::DataType dataType)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| value | Input | Pointer to the data to be written to aclTensor. |
| size | Input | Number of elements to be written. |
| dataType | Input | The data type is `op::DataType` (`ge::DataType`), which converts data to the specified data type before writing it to the aclTensor. |

## Return Values

None

## Constraints

The input pointer cannot be null.

## Examples

```cpp
// Initialize a block of int64 memory and assign the first 10 elements of input to it.
void Func(aclTensor *input) {
    constexpr uint64_t arrayLen = 10;
    int64_t myArray[arrayLen] = {};
    input->SetIntData(myArray, arrayLen, op::DataType::DT_INT64);
}
```
