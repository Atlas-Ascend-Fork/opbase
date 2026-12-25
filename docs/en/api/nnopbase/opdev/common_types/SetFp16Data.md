# SetFp16Data

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:29:36.211Z pushedAt=2026-12-01T08:17:17.251Z nl=2 -->

## Function

Initializes the tensor data by using a memory block of the float16 type for the host tensor allocated by `AllocHostTensor`.

## Prototype

```cpp
void SetFp16Data(const op::fp16_t *value, uint64_t size, op::DataType dataType)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| value | Input | Pointer to the data to be written to aclTensor. |
| size | Input | Number of elements to be written. |
| dataType | Input | The data type is `op::DataType` (`ge::DataType`), which converts data to the specified data type before it is written to the aclTensor. |

## Return Values

None

## Constraints

The input pointer cannot be null.

## Examples

```cpp
// Initialize a block of fp16 memory and assign the first 10 elements of input to it.
void Func(aclTensor *input) {
    constexpr uint64_t arrayLen = 10;
    op::fp16_t myArray[arrayLen] = {};
    input->SetFp16Data(myArray, arrayLen, op::DataType::DT_FLOAT16);
}
```
