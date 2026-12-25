# AllocHostTensor

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:38:43.244Z pushedAt=2026-12-01T08:17:17.451Z nl=2 -->

## Function

This function is a member function of the aclOpExecutor class. It allocates a host-side tensor and provides multiple overloaded functions. You can specify different input attributes, such as different data types.

## Prototype

- Allocate a tensor on the host based on the input information combination.

    ```cpp
    aclTensor *AllocHostTensor(const op::Shape &shape, op::DataType dataType, op::Format format = op::Format::FORMAT_ND)
    ```

    ```cpp
    aclTensor *AllocHostTensor(const op::Shape &storageShape, const op::Shape &originShape, op::DataType dataType, op::Format storageFormat, op::Format originFormat)
    ```

- Allocate a tensor on the host and use the memory of a specified data type as the tensor content.

    ```cpp
    aclTensor *AllocHostTensor(const int64_t *value, uint64_t size, op::DataType dataType)
    ```

    ```cpp
    aclTensor *AllocHostTensor(const uint64_t *value, uint64_t size, op::DataType dataType)
    ```

    ```cpp
    aclTensor *AllocHostTensor(const bool *value, uint64_t size, op::DataType dataType)
    ```

    ```cpp
    aclTensor *AllocHostTensor(const char *value, uint64_t size, op::DataType dataType)
    ```

    ```cpp
    aclTensor *AllocHostTensor(const int32_t *value, uint64_t size, op::DataType dataType)
    ```

    ```cpp
    aclTensor *AllocHostTensor(const uint32_t *value, uint64_t size, op::DataType dataType)
    ```

    ```cpp
    aclTensor *AllocHostTensor(const int16_t *value, uint64_t size, op::DataType dataType)
    ```

    ```cpp
    aclTensor *AllocHostTensor(const uint16_t *value, uint64_t size, op::DataType dataType)
    ```

    ```cpp
    aclTensor *AllocHostTensor(const int8_t *value, uint64_t size, op::DataType dataType)
    ```

    ```cpp
    aclTensor *AllocHostTensor(const uint8_t *value, uint64_t size, op::DataType dataType)
    ```

    ```cpp
    aclTensor *AllocHostTensor(const double *value, uint64_t size, op::DataType dataType)
    ```

    ```cpp
    aclTensor *AllocHostTensor(const float *value, uint64_t size, op::DataType dataType)
    ```

    ```cpp
    aclTensor *AllocHostTensor(const op::fp16_t *value, uint64_t size, op::DataType dataType)
    ```

    ```cpp
    aclTensor *AllocHostTensor(const op::bfloat16 *value, uint64_t size, op::DataType dataType)
    ```

## Parameters

- Allocate a tensor on the host based on the input information combination.

    | Parameter | Input/Output | Description |
    | --- | --- | --- |
    | shape | Input | Sets both the [StorageShape](../common_types/GetStorageShape.md) and [OriginShape](../common_types/GetOriginalShape.md) of aclTensor to the specified shape. |
    | dataType | Input | Specifies the data type of aclTensor. |
    | format | Input | Sets both the [StorageFormat](../common_types/GetStorageFormat.md) and [OriginFormat](../common_types/GetOriginalFormat.md) of aclTensor to the specified format. |
    | storageShape | Input | Sets the [StorageShape](../common_types/GetStorageShape.md) of aclTensor to the specified shape. |
    | originShape | Input | Sets the [OriginShape](../common_types/GetOriginalShape.md) of aclTensor to the specified shape. |
    | storageFormat | Input | Sets the [StorageFormat](../common_types/GetStorageFormat.md) of aclTensor to the specified format. |
    | originFormat | Input | Sets the [OriginFormat](../common_types/GetOriginalFormat.md) of aclTensor to the specified format. |

- Allocate a tensor on the host and use the memory of a specified data type as the tensor content.

    | Parameter | Input/Output | Description |
    | --- | --- | --- |
    | value | Input | Pointer to source data of different data types. |
    | size | Input | Number of elements in the source data. |
    | dataType | Input | Converted data type of the source data, which is written to the tensor. |

## Return Values

Success: allocated aclTensor. Failure: nullptr.

## Constraints

The input pointer cannot be null.

## Examples

```cpp
// Allocate a host-side tensor and copy the data in myArray to the tensor.
void Func(aclOpExecutor *executor) {
    constexpr uint64_t arrayLen = 10;
    int64_t myArray[arrayLen] = {};
    aclTensor *tensor = executor->AllocHostTensor(myArray, arrayLen, op::DataType::DT_INT64);
}
```
