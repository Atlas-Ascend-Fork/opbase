# OP\_LOGE\_FOR\_INVALID\_CONFIG

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:45:22.467Z pushedAt=2026-12-01T08:17:17.589Z nl=2 -->

## Function

Records and reports an invalid configuration item value error. When a value in the configuration file does not match the expected value, an ERROR-level log is output and the EZ0032 error code is reported.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_CONFIG(opName, configFile, item, value, expect)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| opName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| configFile | Input | Configuration file path. Supported types: const char* and std::string. |
| item | Input | Configuration item name. Supported types: const char* and std::string. |
| value | Input | Actual value. Supported types: const char* and std::string. |
| expect | Input | Expected value. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
if (configValue != "3") {
    OP_LOGE_FOR_INVALID_CONFIG("MyOp", "config.ini", "version", configValue.c_str(), "3");
    return ge::GRAPH_FAILED;
}
```
