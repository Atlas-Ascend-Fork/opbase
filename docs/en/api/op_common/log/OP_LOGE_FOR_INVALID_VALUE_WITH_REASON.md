# OP\_LOGE\_FOR\_INVALID\_VALUE\_WITH\_REASON

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:47:37.846Z pushedAt=2026-12-01T08:17:17.651Z nl=2 -->

## Function

Records and reports a parameter value validation error (with a reason). When the value of a specified operator parameter is incorrect, an ERROR-level log (including the specific reason) is output and the EZ0026 error code is reported.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_VALUE_WITH_REASON(entityName, paramName, incorrectValue, reason)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramName | Input | Parameter name. Supported types: const char* and std::string. |
| incorrectValue | Input | Actual parameter value. Supported types: const char* and std::string. |
| reason | Input | Error reason. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: Parameter output_size of UpsampleNearest3D has incorrect value
//          (2147483648, 512, 512). Reason: Each value of output_size must be less than or equal to
//          INT32_MAX.
if (outputSizeVal > INT32_MAX) {
    OP_LOGE_FOR_INVALID_VALUE_WITH_REASON("UpsampleNearest3D", "output_size",
        outputSizeStr.c_str(),
        "Each value of output_size must be less than or equal to INT32_MAX.");
    return ge::GRAPH_FAILED;
}
```
