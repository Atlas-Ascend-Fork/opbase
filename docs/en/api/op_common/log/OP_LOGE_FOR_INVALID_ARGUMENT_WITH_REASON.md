# OP\_LOGE\_FOR\_INVALID\_ARGUMENT\_WITH\_REASON

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:45:01.555Z pushedAt=2026-12-01T08:17:17.580Z nl=2 -->

## Function

Records and reports an invalid parameter error (with a reason). When a specified parameter of the operator is invalid, an ERROR-level log is output and error code EZ0037 is reported.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_ARGUMENT_WITH_REASON(entityName, paramName, reason)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* or std::string. |
| paramName | Input | Parameter name. Supported types: const char* or std::string. |
| reason | Input | Error reason. Supported types: const char* or std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
if (axesSize > xShape.GetDimNum()) {
    OP_LOGE_FOR_INVALID_ARGUMENT_WITH_REASON("MyOp", "axes", "axes size exceeds input dim num");
    return ge::GRAPH_FAILED;
}
```
