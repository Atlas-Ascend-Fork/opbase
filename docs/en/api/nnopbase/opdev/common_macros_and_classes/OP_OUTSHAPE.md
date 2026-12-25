# OP\_OUTSHAPE

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:26:52.286Z pushedAt=2026-12-01T08:17:17.189Z nl=2 -->

## Function

Stores the aclTensor of the output shape of an operator, for example, NonZero, which needs to compute the result to determine the output shape.

## Prototype

```cpp
OP_OUTSHAPE(x...)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| x... | Input | Combination of aclTensor (storing the output tensor shape) and index of the tensor (whose output shape needs to be updated). |

## Constraints

Only one aclTensor (outShapeTensor) that stores the output tensor shape is supported. Its corresponding shape is the number of tensors to refresh multiplied by 9. The shape of each output tensor occupies 9 positions. The first position indicates the number of dimensions, and the remaining 8 positions indicate the specific value of each dimension.

## Examples

```cpp
// Indicate that the operator stores the output tensor shape into outShapeTensor and uses it to update the shape of the output tensor with idx=0.
OP_OUTSHAPE({outShapeTensor, 0});

// When refreshing the shapes of multiple output tensors, refer to the following example. In this example, the shapes of the three output tensors with idx=0, 3, and 4 need to be updated.
// Host side
Shape outShapeShape{9 * 3}; // Each output tensor occupies 9 elements, and 3 output tensors are refreshed in this example.
auto outShapeTensor = executor->AllocTensor(outShapeShape, DataType::DT_INT64, Format::FORMAT_ND);
aclnnStatus ret =
    ADD_TO_LAUNCHER_LIST_AICORE(
        xxx,
        OP_INPUT(...),
        OP_OUTPUT(...),
        OP_ATTR(...),
        OP_OUTSHAPE({outShapeTensor, 0}),
        OP_OUTSHAPE({outShapeTensor, 3}),
        OP_OUTSHAPE({outShapeTensor, 4}),
        );

// Kernel side
__aicore__ inline void CopyOutShape(uint64_t dimNums1, uint64_t *dimNums2, uint64_t dimNums3)
{
    LocalTensor<uint64_t> shapeTensor = shapeBuf_.Get<uint64_t>();
    shapeTensor.SetValue(0, 1);                // Dimension information of the first output tensor
    shapeTensor.SetValue(1, dimNums1);         // Shape value of the first dimension of the first output tensor
    shapeTensor.SetValue(9, 2);                // Dimension information of the second output tensor
    shapeTensor.SetValue(10, *(dimNums2));     // Shape value of the first dimension of the second output tensor
    shapeTensor.SetValue(11, *(dimNums2+1));   // Shape value of the second dimension of the second output tensor
    shapeTensor.SetValue(18, 1);               // Dimension information of the third output tensor
    shapeTensor.SetValue(19, dimNums3);        // Shape value of the first dimension of the third output tensor
    ...
    DataCopyPad(...);
}
```
