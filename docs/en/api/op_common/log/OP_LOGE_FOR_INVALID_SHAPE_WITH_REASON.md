# OP\_LOGE\_FOR\_INVALID\_SHAPE\_WITH\_REASON

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:46:23.958Z pushedAt=2026-12-01T08:17:17.616Z nl=2 -->

## Function

Records and reports a parameter shape validation error (with a reason). When the shape of a specified operator parameter is incorrect, an ERROR-level log (including the specific reason) is output and the EZ0009 error code is reported.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_SHAPE_WITH_REASON(entityName, paramName, incorrectShape, reason)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramName | Input | Parameter name. Supported types: const char* and std::string. |
| incorrectShape | Input | Actual shape, in the format "[1,128]". Supported types: const char* and std::string. |
| reason | Input | Error reason description. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: Parameter indices 0th tensor of DynamicStitch has incorrect shape [2,-1,128].
//          Reason: The input indices's tensor has negative dimension.
if (hasNegativeDim) {
    OP_LOGE_FOR_INVALID_SHAPE_WITH_REASON("DynamicStitch",
        "indices 0th tensor", "[2,-1,128]",
        "The input indices's tensor has negative dimension.");
    return ge::GRAPH_FAILED;
}
```
