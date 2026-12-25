# Contiguous

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:35:15.774Z pushedAt=2026-12-01T08:17:17.372Z nl=2 -->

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
- Atlas 200I/500 A2 inference products: Supported
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas inference products: Supported
<!-- end id5 -->
<!-- npu="910" id6 -->
- Atlas training products: Supported
<!-- end id6 -->

## Function

This function is a common L0 API that converts a non-contiguous tensor into a contiguous tensor.

The input tensor of an L2 API may be non-contiguous. Generally, an L0 operator supports only a contiguous tensor as input. Therefore, convert the tensor into a contiguous one before using it as the input of other L0 operators.

The input tensor may be contiguous. The API handles this case internally.

## Prototype

```cpp
const aclTensor *Contiguous(const aclTensor *x, aclOpExecutor *executor)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| x | Input | Input tensor to be converted. The data type and data format are not limited. The input is not required to be contiguously stored, but the data it represents must be within the Storage range. |
| executor | Input | Op executor that contains the operator computation flow. |

## Return Values

If the conversion succeeds, a contiguous aclTensor is returned. If the conversion fails, nullptr is returned.

## Constraints

The input tensor must be a valid tensor. The data represented by Shape and Stride must be within the Storage size range. For example: shape = \(2, 3\), stride = \(10, 30\), storageSize = 8. The actual data space exceeds the Storage size 8, so the tensor is invalid and the Contiguous API returns nullptr.

## Examples

```cpp
// Create an OpExecutor using the boilerplate.
auto uniqueExecutor = CREATE_EXECUTOR();
// Convert x if it is non-contiguous.
auto xContiguous = l0op::Contiguous(x, uniqueExecutor.get());
```
