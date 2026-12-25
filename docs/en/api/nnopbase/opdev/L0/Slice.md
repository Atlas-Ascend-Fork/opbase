# Slice

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:35:52.287Z pushedAt=2026-12-01T08:17:17.382Z nl=2 -->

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

Extracts the required slice from the input tensor.

## Prototype

```cpp
const aclTensor *Slice(const aclTensor *x, const aclTensor *y, const aclTensor *offset, const aclTensor *size, aclOpExecutor *executor)
```

```cpp
const aclTensor *Slice(const aclTensor *x, const aclIntArray *offsets, const aclIntArray *size, aclOpExecutor *executor)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| x | Input | Input tensor. Supported data types: FLOAT16, FLOAT, BOOL, INT8, UINT8, INT16, UINT16, INT32, UINT32, INT64, BFLOAT16, UINT64. Supported data format: ND. |
| y | Output | Used only in prototype 1. Output tensor after slicing. Supported data types: FLOAT16, FLOAT, BOOL, INT8, UINT8, INT16, UINT16, INT32, UINT32, INT64, BFLOAT16, UINT64. Supported data format: ND. |
| offsets | Input | Used only in prototype 2. const aclIntArray* type. Indicates the start position of the slice in each dimension of input x. Its shape is the dimension of x. Supported data types: INT32, INT64. Data format: ND. |
| offset | Input | Used only in prototype 1. const aclTensor* type. Indicates the start position of the slice in each dimension of input x. Its shape is the dimension of x. Supported data types: INT32, INT64. Supported data format: ND. |
| size | Input | Size of the slice in each dimension of input x. Its shape is the dimension of x. Prototype 2 uses the aclIntArray\* type, and prototype 1 uses the aclTensor\* type. Supported data types: INT32, INT64. Supported data format: ND. |
| executor | Input | Op executor that contains the operator computation flow. |

<!-- npu="A3,910b" id7 -->
> **Note**: BFLOAT16 applies only to the following products:
>
> - Atlas A2 products
> - Atlas A3 products
<!-- end id7 -->

## Return Values

Returns a tensor whose type is the same as the input tensor and whose `shape` is `size`.

## Constraints

None

## Examples

```cpp
// Call l0op::Slice to process each block.
// Prototype 2 (aclIntArray inputs):
auto sliceRes = l0op::Slice(x, offsetArray, sizeArray, executor);
// Prototype 1 (aclTensor inputs):
auto sliceResByTensor = l0op::Slice(xTensor, yTensor, offsetTensor, sizeTensor, executor);
```
