# SetFloatData

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:29:28.998Z pushedAt=2026-12-01T08:17:17.248Z nl=2 -->

## Function

Initializes the data of a host-side tensor, allocated by `AllocHostTensor`, using a block of memory of type `float`.

## Prototype

```cpp
void SetFloatData(const float *value, uint64_t size, op::DataType dataType)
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
// Initialize a block of float memory and assign the first 10 elements of input to it.
void Func(aclTensor *input) {
    constexpr uint64_t arrayLen = 10;
    float myArray[arrayLen] = {};
    input->SetFloatData(myArray, arrayLen, op::DataType::DT_FLOAT);
}
```
