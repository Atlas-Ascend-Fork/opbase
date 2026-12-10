# OP\_LOGE\_WITH\_INVALID\_INPUT\_SHAPE

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:48:31.110Z pushedAt=2026-12-01T08:17:17.675Z nl=2 -->

> **Note:** This API will be deprecated in December 2027. Use [OP_LOGE_FOR_INVALID_SHAPE](OP_LOGE_FOR_INVALID_SHAPE.md)/[OP_LOGE_FOR_INVALID_SHAPE_WITH_REASON](OP_LOGE_FOR_INVALID_SHAPE_WITH_REASON.md) instead.

## Function

Records and reports an operator input shape validation error. When the shape of a specified input tensor of the operator does not match the expected shape, an ERROR-level log is output and error code EZ0001 is reported.

## Prototype

```cpp
OP_LOGE_WITH_INVALID_INPUT_SHAPE(entityName, index, incorrectShape, correctShape)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| index | Input | Input tensor index (starting from 0), of the int type. |
| incorrectShape | Input | Actual input shape, in the format such as "[1,128,128]". Supported types: const char* and std::string. |
| correctShape | Input | Expected input shape, in the format such as "[1,256,256]". Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: The 0th input of MatMul has incorrect shape [128,128]. It should be [256,512].
const gert::Shape expectedShape({256, 512});
if (inputShape != expectedShape) {
    std::string incorrectShape = Ops::Base::ToString(inputShape);
    OP_LOGE_WITH_INVALID_INPUT_SHAPE("MatMul", 0, incorrectShape.c_str(), "[256,512]");
    return ge::GRAPH_FAILED;
}
```
