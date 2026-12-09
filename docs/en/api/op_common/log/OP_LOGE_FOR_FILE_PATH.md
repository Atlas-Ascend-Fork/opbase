# OP\_LOGE\_FOR\_FILE\_PATH

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:44:53.466Z pushedAt=2026-12-01T08:17:17.578Z nl=2 -->

## Function

Records and reports the invalid file path error. When the input file path is invalid, outputs an ERROR-level log and reports the EZ0029 error code.

## Prototype

```cpp
OP_LOGE_FOR_FILE_PATH(opName, filePath, reason)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| opName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| filePath | Input | File path. Supported types: const char* and std::string. |
| reason | Input | Error reason. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
if (access(filePath, F_OK) != 0) {
    OP_LOGE_FOR_FILE_PATH("MyOp", filePath, "file does not exist");
    return ge::GRAPH_FAILED;
}
```
