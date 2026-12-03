# OP\_LOGE\_FOR\_INVALID\_CONFIG\_WITH\_REASON

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:45:09.601Z pushedAt=2026-12-01T08:17:17.583Z nl=2 -->

## Function

Records and reports an invalid configuration item value error (with a reason). When a value in the configuration file is invalid, outputs an ERROR-level log and reports the EZ0033 error code.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_CONFIG_WITH_REASON(opName, configFile, item, value, reason)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| opName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| configFile | Input | Configuration file path. Supported types: const char* and std::string. |
| item | Input | Configuration item name. Supported types: const char* and std::string. |
| value | Input | Actual value. Supported types: const char* and std::string. |
| reason | Input | Error reason. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following key code is for reference only and cannot be copied and run directly:

```cpp
if (!IsValidConfig(value)) {
    OP_LOGE_FOR_INVALID_CONFIG_WITH_REASON("MyOp", "config.ini", "block_size", value.c_str(), "out of range");
    return ge::GRAPH_FAILED;
}
```
