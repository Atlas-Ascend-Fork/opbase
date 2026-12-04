# OP\_LOGE\_FOR\_INVALID\_CONFIGS\_WITH\_REASON

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:45:16.894Z pushedAt=2026-12-01T08:17:17.586Z nl=2 -->

## Function

Records and reports the error of multiple invalid configuration item values (with a reason). When the values of multiple items in the configuration file are invalid, an ERROR-level log is output and error code EZ0034 is reported.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_CONFIGS_WITH_REASON(opName, configFile, items, values, reason)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| opName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| configFile | Input | Configuration file path. Supported types: const char* and std::string. |
| items | Input | List of configuration item names. Supported types: const char* and std::string. Multiple names are separated by commas, for example, "block_size, ub_size". |
| values | Input | List of actual values. Supported types: const char* and std::string. Multiple values are separated by commas, in one-to-one correspondence with items. |
| reason | Input | Error reason. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
OP_LOGE_FOR_INVALID_CONFIGS_WITH_REASON("MyOp", "config.ini", "block_size, ub_size", "128, 64", "value exceeds limit");
```
