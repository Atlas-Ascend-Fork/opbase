# OP\_LOGE\_FOR\_INVALID\_FORMAT\_WITH\_REASON

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:45:45.576Z pushedAt=2026-12-01T08:17:17.599Z nl=2 -->

## Function

Records and reports a parameter format validation error (with a reason). When the specified parameter format of an operator is invalid, an ERROR-level log is output and error code EZ0035 is reported.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_FORMAT_WITH_REASON(entityName, paramName, incorrectFormat, reason)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramName | Input | Parameter name. Supported types: const char* and std::string. |
| incorrectFormat | Input | Actual format, such as "NHWC". Supported types: const char* and std::string. |
| reason | Input | Error cause. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
if (!IsSupportedFormat(format)) {
    OP_LOGE_FOR_INVALID_FORMAT_WITH_REASON("MyOp", "x", "NDHWC", "only support NCHW and NHWC");
    return ge::GRAPH_FAILED;
}
```
