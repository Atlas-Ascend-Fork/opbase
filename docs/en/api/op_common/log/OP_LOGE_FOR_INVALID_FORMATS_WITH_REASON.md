# OP\_LOGE\_FOR\_INVALID\_FORMATS\_WITH\_REASON

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:45:58.408Z pushedAt=2026-12-01T08:17:17.605Z nl=2 -->

## Function

Records and reports a format validation error for multiple parameters (with a reason). When multiple parameters of an operator have incorrect formats, it generates an ERROR-level log (including the specific reason) and reports the EZ0018 error code.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_FORMATS_WITH_REASON(entityName, paramNames, incorrectFormats, reason)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramNames | Input | List of parameter names. Supported types: const char* and std::string. Multiple names are concatenated into a single string in a self-defined format (for example, "x, mask"). |
| incorrectFormats | Input | List of actual formats. Supported types: const char* and std::string. Multiple values are concatenated into a single string, in one-to-one correspondence with paramNames. |
| reason | Input | Error reason. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: Parameters x and y of OperatorName have incorrect formats ND and NCHW.
//          Reason: The formats of all inputs must match.
if (xFormat != yFormat) {
    std::string formatMsg = Ops::Base::ToString(xFormat) + " and " + Ops::Base::ToString(yFormat);
    OP_LOGE_FOR_INVALID_FORMATS_WITH_REASON("OperatorName", "x and y",
        formatMsg.c_str(), "The formats of all inputs must match.");
    return ge::GRAPH_FAILED;
}
```
