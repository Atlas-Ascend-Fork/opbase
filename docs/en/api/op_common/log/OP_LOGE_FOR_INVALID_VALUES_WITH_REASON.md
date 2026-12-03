# OP\_LOGE\_FOR\_INVALID\_VALUES\_WITH\_REASON

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:47:57.881Z pushedAt=2026-12-01T08:17:17.656Z nl=2 -->

## Function

Records and reports a validation error on multiple parameter values (with a reason). When multiple parameter values of an operator are incorrect, it outputs an ERROR-level log (including the specific reason) and reports the EZ0027 error code.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_VALUES_WITH_REASON(entityName, paramNames, incorrectValues, reason)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramNames | Input | Parameter name list. Supported types: const char* and std::string. |
| incorrectValues | Input | Actual parameter value list. Supported types: const char* and std::string. |
| reason | Input | Error reason. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: Parameters align_corners and half_pixel_centers of ResizeNearestNeighborV2Grad have
//          incorrect values true and true. Reason: The values of attributes align_corners and
//          half_pixel_centers cannot be true at the same time.
if (alignCorners_ && halfPixelCenters_) {
    OP_LOGE_FOR_INVALID_VALUES_WITH_REASON("ResizeNearestNeighborV2Grad",
        "align_corners and half_pixel_centers", "true and true",
        "The values of attributes align_corners and half_pixel_centers cannot be true at the same time.");
    return ge::GRAPH_FAILED;
}
```
