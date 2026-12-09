# OP\_LOGE\_FOR\_INVALID\_SHAPESIZE\_WITH\_REASON

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:47:03.504Z pushedAt=2026-12-01T08:17:17.632Z nl=2 -->

## Function

Records and reports a parameter shape size validation error (with a reason). When the shape size of a specified operator parameter is incorrect, an ERROR-level log (with the specific reason) is output and the EZ0015 error code is reported.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_SHAPESIZE_WITH_REASON(entityName, paramName, incorrectSize, reason)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramName | Input | Parameter name. Supported types: const char* and std::string. |
| incorrectSize | Input | String representation of the actual shape size, for example, "144" (total number of elements) or "[144,144,1]" (shape). Supported types: const char* and std::string. |
| reason | Input | Error reason. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: Parameter y of ResizeLinear has incorrect shape size [144,144,1].
//          Reason: The linear-dimension of output y must be equal to value (256) of input parameter size.
if (yShape.GetShapeSize() != expectedSize) {
    OP_LOGE_FOR_INVALID_SHAPESIZE_WITH_REASON("ResizeLinear", "y",
        Ops::Base::ToString(yShape),
        "The linear-dimension of output y must be equal to value (256) of input parameter size.");
    return ge::GRAPH_FAILED;
}
```
