# Cast

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:35:05.181Z pushedAt=2026-12-01T08:17:17.367Z nl=2 -->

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

Converts an input tensor to the specified data type.

## Prototype

```cpp
const aclTensor *Cast(const aclTensor *self, op::DataType dstDtype, aclOpExecutor *executor)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| self | Input | Input tensor to be converted. Supported data types: FLOAT16, FLOAT, DOUBLE, BFLOAT16, INT8, UINT8, INT16, UINT16, INT32, UINT32, INT64, UINT64, BOOL, COMPLEX64, COMPLEX128. Supported data format: ND. |
| dstDtype | Input | Target dtype after conversion. Supported data types: FLOAT16, FLOAT, DOUBLE, BFLOAT16, INT8, UINT8, INT16, UINT16, INT32, UINT32, INT64, UINT64, BOOL, COMPLEX64, COMPLEX128. |
| executor | Input | Op executor that contains the operator computation flow. |

<!-- npu="A3,910b" id7 -->
> **Note**: BFLOAT16 applies only to the following products:
>
> - Atlas A2 products
> - Atlas A3 products
<!-- end id7 -->

## Return Values

Returns a tensor of the dstDtype type.

## Constraints

None

## Examples

```cpp
// Boilerplate for creating an OpExecutor.
auto uniqueExecutor = CREATE_EXECUTOR();

auto selfCasted = self;
// When self is of the boolean type, use the Cast API to convert it to uint8 for integer computation.
if (self->GetDataType() == op::DataType::DT_BOOL) {
  selfCasted = l0op::Cast(self, op::DataType::DT_UINT8, uniqueExecutor.get());
  CHECK_RET(selfCasted != nullptr, ACLNN_ERR_PARAM_NULLPTR);
}
```
