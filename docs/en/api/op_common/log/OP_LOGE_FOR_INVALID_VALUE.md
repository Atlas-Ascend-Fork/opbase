# OP\_LOGE\_FOR\_INVALID\_VALUE

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:47:49.387Z pushedAt=2026-12-01T08:17:17.654Z nl=2 -->

## Function

Records and reports a parameter value validation error. When a specified parameter value of an operator does not match the expected value, an ERROR-level log is output and error code EZ0024 is reported.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_VALUE(entityName, paramName, incorrectValue, correctValue)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramName | Input | Parameter name. Supported types: const char* and std::string. |
| incorrectValue | Input | Actual parameter value. Supported types: const char* and std::string. |
| correctValue | Input | Expected parameter value. Supported types: const char* and std::string. Either a specific value or a constraint description (for example, "in range of [1, 16]") can be passed. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: Parameter sp of AttentionUpdate has incorrect value 17. It should be
//          in range of [1, 16].
if (sp_ < 1 || sp_ > 16) {
    OP_LOGE_FOR_INVALID_VALUE("AttentionUpdate", "sp", std::to_string(sp_), "in range of [1, 16]");
    return ge::GRAPH_FAILED;
}
```
