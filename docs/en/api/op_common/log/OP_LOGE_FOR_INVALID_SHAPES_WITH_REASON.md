# OP\_LOGE\_FOR\_INVALID\_SHAPES\_WITH\_REASON

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:46:58.494Z pushedAt=2026-12-01T08:17:17.630Z nl=2 -->

## Function

Records and reports a shape validation error for multiple parameters (with a reason). When the shapes of multiple parameters of an operator are incorrect, an ERROR-level log (including the specific cause) is output and the EZ0010 error code is reported.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_SHAPES_WITH_REASON(entityName, paramNames, incorrectShapes, reason)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramNames | Input | List of parameter names. Supported types: const char* and std::string. |
| incorrectShapes | Input | List of actual shapes. Supported types: const char* and std::string. |
| reason | Input | Error reason. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: Parameters indices 0th tensor and x 0th tensor of DynamicStitch have incorrect shapes
//          [2,3] and [4,5,6]. Reason: The shape of indices's tensor should match the shape formed by
//          the first 2 axes of x's corresponding tensor.
if (indicesShape != expectedShape) {
    std::string shapeMsg = Ops::Base::ToString(indicesShape) + " and " + Ops::Base::ToString(xShape);
    OP_LOGE_FOR_INVALID_SHAPES_WITH_REASON("DynamicStitch",
        "indices 0th tensor and x 0th tensor", shapeMsg.c_str(),
        "The shape of indices's tensor should match the shape formed by the "
        "first 2 axes of x's corresponding tensor.");
    return ge::GRAPH_FAILED;
}
```
