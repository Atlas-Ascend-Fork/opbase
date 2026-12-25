# SetData

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:29:07.539Z pushedAt=2026-12-01T08:17:17.240Z nl=2 -->

## Function

Sets the data at a specified position in a host-side tensor allocated by `AllocHostTensor`.

## Prototype

- Set the value at a specified index for a tensor.

    ```cpp
    void SetData(int64_t index, const T value, op::DataType dataType)
    ```

- Initialize tensor data using an existing memory block.

    ```cpp
    void SetData(const T *value, uint64_t size, op::DataType dataType)
    ```

## Parameters

> **Note**: For details about `ge::DataType`, see "ge Namespace > DataType" in [Basic Data Structures and APIs](https://www.hiascend.com/en/document/redirect/CannCommunitybasicopapi).

- API for setting the value at a specified index for a tensor

| Parameter | Input/Output | Description |
| --- | --- | --- |
| index | Input | Index of the `aclTensor` element to be set. |
| value | Input | Target value of the specified `aclTensor` element. |
| dataType | Input | The data type is `op::DataType` (that is, `ge::DataType`). The value is converted to the specified data type and then written to `aclTensor`. |

- API for using an existing memory block to initialize tensor data

| Parameter | Input/Output | Description |
| --- | --- | --- |
| value | Input | Pointer to the data to be written to aclTensor. |
| size | Input | Number of elements to be written. |
| dataType | Input | The data type is `op::DataType` (that is, `ge::DataType`). The value is converted to the specified data type and then written to `aclTensor`. |

## Return Values

None

## Constraints

The input pointer cannot be null.

## Examples

```cpp
// Initialize an int64_t memory block, assign the first 10 numbers of input to it, and set the 11th number of input to the first number of myArray.
void Func(aclTensor *input) {
    constexpr uint64_t arrayLen = 10;
    int64_t myArray[arrayLen] = {};
    input->SetData(myArray, arrayLen, op::DataType::DT_INT64);
    constexpr int64_t eleventhIndex = arrayLen; // Index of the 11th element of input (index starts from 0)
    input->SetData(eleventhIndex, myArray[0], op::DataType::DT_INT64);
}
```
