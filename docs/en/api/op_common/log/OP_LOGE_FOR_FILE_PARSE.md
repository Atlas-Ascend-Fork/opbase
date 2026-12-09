# OP\_LOGE\_FOR\_FILE\_PARSE

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:44:48.728Z pushedAt=2026-12-01T08:17:17.575Z nl=2 -->

## Function

Records and reports file parsing failure errors. When file content parsing fails, outputs an ERROR-level log and reports the EZ0031 error code.

## Prototype

```cpp
OP_LOGE_FOR_FILE_PARSE(opName, fileName, reason)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| opName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| fileName | Input | File name. Supported types: const char* and std::string. |
| reason | Input | Reason for parsing failure. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
if (!ParseJsonFile(fileName, config)) {
    OP_LOGE_FOR_FILE_PARSE("MyOp", fileName, "invalid json format");
    return ge::GRAPH_FAILED;
}
```
