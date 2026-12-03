# TransDataSpecial

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:36:01.249Z pushedAt=2026-12-01T08:17:17.388Z nl=2 -->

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

This function does not change the values of the tensor data. It converts the tensor data format. Its function is similar to that of [TransData](TransData.md).

Specifically, it converts the data format of the user input tensor to the specified dstPrimaryFormat.

## Prototype

```cpp
const aclTensor *TransDataSpecial(const aclTensor *x, op::Format dstPrimaryFormat, int64_t groups, aclOpExecutor *executor)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| x | Input | Tensor to be converted. Supported data types: FLOAT16, FLOAT32, INT32, UINT32, INT8, UINT8. |
| dstPrimaryFormat | Input | Target format to which the input tensor is converted. |
| groups | Input | Group parameter, passed in for grouped conversion. Supported data type: INT64. |
| executor | Input | Op executor that contains the operator computation flow. |

## Return Values

Returns a tensor whose data format is dstPrimaryFormat.

## Constraints

When the input tensor data type is FLOAT32, INT32, or UINT32, C0 can only be processed as 16.

## Examples

```cpp
// Create the OpExecutor using the boilerplate.
auto uniqueExecutor = CREATE_EXECUTOR();
// Convert the format of gradOutputReFormat to NC1HWC0.
auto gradOutputTransData = l0op::TransDataSpecial(gradOutputReFormat, op::Format::FORMAT_NC1HWC0, 0,uniqueExecutor.get());
```
