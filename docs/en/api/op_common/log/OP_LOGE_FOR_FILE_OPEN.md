# OP\_LOGE\_FOR\_FILE\_OPEN

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:44:44.043Z pushedAt=2026-12-01T08:17:17.573Z nl=2 -->

## Function

Records and reports file open failures. When a file cannot be opened, outputs an ERROR-level log and reports the EZ0030 error code.

## Prototype

```cpp
OP_LOGE_FOR_FILE_OPEN(opName, filePath, reason)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| opName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| filePath | Input | File path. Supported types: const char* and std::string. |
| reason | Input | Reason for the open failure. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
std::ifstream ifs(filePath);
if (!ifs.is_open()) {
    OP_LOGE_FOR_FILE_OPEN("MyOp", filePath, "permission denied");
    return ge::GRAPH_FAILED;
}
```
