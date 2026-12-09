# ReFormat

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:35:33.852Z pushedAt=2026-12-01T08:17:17.380Z nl=2 -->

## Applicable Products

<!-- npu="950" id1 -->
- Ascend 950PR&950DT products: Not supported
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3 products: Supported
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2 products: Supported
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2 inference products: Not supported
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas inference products: Supported
<!-- end id5 -->
<!-- npu="910" id6 -->
- Atlas training products: Supported
<!-- end id6 -->

## Function

This function does not change the value of the tensor data. When the specified format and the input x have the same dimensions, it sets the input data format as the target format.

Specifically, it unifies the viewFormat, originalFormat, and storageFormat of the user input tensor into the specified format.

## Prototype

```cpp
const aclTensor *ReFormat(const aclTensor *x, const op::Format &format, aclOpExecutor *executor=nullptr)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| x | Input | Tensor to be converted. Supported data types: FLOAT16, FLOAT32, INT32, UINT32, INT8, UINT8. |
| format | Input | Target format to which the input tensor is converted. |
| executor | Input | Op executor that contains the operator computation flow. |

## Return Values

Returns the tensor whose data format is converted to the target format.

## Constraints

The dimensions of the input tensor must be the same as those of the specified format.

## Examples

```cpp
// Reformat the input to the NCHW format.
auto reformatInput = l0op::ReFormat(unsqueezedInput, op::Format::FORMAT_NCHW);
CHECK_RET(reformatInput != nullptr, nullptr);
```
