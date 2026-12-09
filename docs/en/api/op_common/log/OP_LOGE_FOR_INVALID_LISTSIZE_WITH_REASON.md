# OP\_LOGE\_FOR\_INVALID\_LISTSIZE\_WITH\_REASON

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:46:09.686Z pushedAt=2026-12-01T08:17:17.610Z nl=2 -->

## Function

Records and reports a parameter list size validation error (with a reason). When the specified parameter list size of an operator is invalid, an ERROR-level log is output and the EZ0038 error code is reported.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_LISTSIZE_WITH_REASON(entityName, paramName, incorrectSize, reason)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramName | Input | Parameter name. Supported types: const char* and std::string. |
| incorrectSize | Input | Actual list size. Supported types: const char* and std::string. |
| reason | Input | Error cause. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
if (listSize > maxListSize) {
    OP_LOGE_FOR_INVALID_LISTSIZE_WITH_REASON("MyOp", "dims", std::to_string(listSize).c_str(), "exceeds max limit");
    return ge::GRAPH_FAILED;
}
```
