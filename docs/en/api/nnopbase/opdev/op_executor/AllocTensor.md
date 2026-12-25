# AllocTensor

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:39:08.628Z pushedAt=2026-12-01T08:17:17.459Z nl=2 -->

## Function

This function is a member function of the aclOpExecutor class. It allocates a device-side tensor and provides multiple overloaded functions to specify different attributes.

## Prototype

```cpp
aclTensor* AllocTensor(const op::Shape& shape, op::DataType dataType, op::Format format = op::Format::FORMAT_ND)
```

```cpp
aclTensor* AllocTensor(const op::Shape& storageShape, const op::Shape& originShape, op::DataType dataType,
                       op::Format storageFormat, op::Format originFormat)
```

```cpp
aclTensor* AllocTensor(op::DataType dataType, op::Format storageFormat, op::Format originFormat)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| shape | Input | Sets both the [StorageShape](../common_types/GetStorageShape.md) and [OriginShape](../common_types/GetOriginalShape.md) of the aclTensor to the specified shape. |
| dataType | Input | Specifies the data type of aclTensor. |
| format | Input | Sets both the [StorageFormat](../common_types/GetStorageFormat.md) and [OriginFormat](../common_types/GetOriginalFormat.md) of the aclTensor to the specified format. |
| storageShape | Input | Sets the [StorageShape](../common_types/GetStorageShape.md) of the aclTensor to the specified shape. |
| originShape | Input | Sets the [OriginShape](../common_types/GetOriginalShape.md) of the aclTensor to the specified shape. |
| storageFormat | Input | Sets the [StorageFormat](../common_types/GetStorageFormat.md) of the aclTensor to the specified format. |
| originFormat | Input | Sets the [OriginFormat](../common_types/GetOriginalFormat.md) of the aclTensor to the specified format. |

## Return Values

Success: allocated aclTensor. Failure: nullptr.

## Constraints

If the memory allocation fails, nullptr is returned. The caller must check for nullptr.

## Examples

```cpp
// Allocate an int64 ND tensor with shape [1, 2, 3, 4, 5].
void Func(aclOpExecutor *executor) {
    op::Shape newShape;
    for (int64_t i = 1; i <= 5; i++) {
        newShape.AppendDim(i);
    }
    aclTensor *tensor = executor->AllocTensor(newShape, op::DataType::DT_INT64, op::Format::FORMAT_ND);
}
```
