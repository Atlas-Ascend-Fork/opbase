# TransData

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:36:07.518Z pushedAt=2026-12-01T08:17:17.391Z nl=2 -->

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

This function does not change the values of the tensor data. It converts the data format of the tensor.

Specifically, it converts the data format of the input tensor to the specified dstPrimaryFormat.

## Prototype

```cpp
const aclTensor *TransData(const aclTensor *x, op::Format dstPrimaryFormat, int64_t groups, aclOpExecutor *executor)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| x | Input | Tensor to be converted. Supported data types: FLOAT16, FLOAT32, INT32, UINT32, INT8, UINT8. |
| dstPrimaryFormat | Input | Target format to which the input tensor is converted. |
| groups | Input | Grouping parameter, passed in for grouped conversion. Supported data type: INT64. |
| executor | Input | Op executor that contains the operator computation flow. |

## Return Values

Returns a tensor whose data format is dstPrimaryFormat.

## Constraints

When the input tensor data type is FLOAT32, INT32, or UINT32, C0 can only be processed as 8.

## Examples

```cpp
// Convert the tensor format from NC1HWC0 to NCHW.
auto transGradInput = l0op::TransData(gradInputNC1HWC0, op::Format::FORMAT_NCHW, params.groups, executor);
CHECK_RET(transGradInput != nullptr, ACLNN_ERR_INNER_NULLPTR);
```
