# Pad

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:35:33.048Z pushedAt=2026-12-01T08:17:17.377Z nl=2 -->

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

Fills each dimension of the input tensor according to the size specified by `paddings`, with a fill value of 0.

## Prototype

```cpp
const aclTensor* Pad(const aclTensor* self, const aclTensor* paddings, aclOpExecutor* executor)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| self | Input | Input tensor to be filled. Supported data types: FLOAT16, FLOAT, INT16, UINT16, INT32, INT64, BFLOAT16, INT8. Supported data format: ND. |
| paddings | Input | Size by which each dimension of the input tensor is filled. Shape: [self.dim, 2]. Supported data types: INT32, INT64. Supported data format: ND. |
| executor | Input | Op executor that contains the operator computation flow. |

<!-- npu="A3,910b" id7 -->
> **Description**: BFLOAT16 and INT8 apply only to the following products:
>
> - Atlas A2 products
> - Atlas A3 products
<!-- end id7 -->

## Return Values

Returns the tensor filled with 0.

## Constraints

None

## Examples

```cpp
// Call l0op::Pad to pad self.
auto paddedTensor = l0op::Pad(self, paddings, executor);
```
