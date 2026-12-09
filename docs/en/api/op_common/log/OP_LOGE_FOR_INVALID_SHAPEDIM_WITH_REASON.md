# OP\_LOGE\_FOR\_INVALID\_SHAPEDIM\_WITH\_REASON

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:46:36.651Z pushedAt=2026-12-01T08:17:17.622Z nl=2 -->

## Function

Records and reports a parameter shape dimension validation error (with a reason). When the shape dimension of a specified operator parameter is incorrect, an ERROR-level log (including the specific reason) is output and error code EZ0012 is reported.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_SHAPEDIM_WITH_REASON(entityName, paramName, incorrectDim, reason)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramName | Input | Parameter name. Supported types: const char* and std::string. |
| incorrectDim | Input | Actual dimension (for example, "2D"). Supported types: const char* and std::string. |
| reason | Input | Error reason. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: Parameter query of ApplyRotaryPosEmb has incorrect shape dim 3D.
//          Reason: The shape dims of input query must be 4 when the attr layout is 1 (BSND).
if (queryDimNum != 4 && layout_ == 1) {
    std::string dimStr = std::to_string(queryDimNum) + "D";
    OP_LOGE_FOR_INVALID_SHAPEDIM_WITH_REASON("ApplyRotaryPosEmb", "query",
        dimStr.c_str(),
        "The shape dims of input query must be 4 when the attr layout is 1 (BSND).");
    return ge::GRAPH_FAILED;
}
```
