# OP\_LOGE\_WITH\_INVALID\_INPUT

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:48:50.922Z pushedAt=2026-12-01T08:17:17.681Z nl=2 -->

> **Note:** This API is deprecated. Use [OP_LOGE_FOR_INVALID_VALUE](OP_LOGE_FOR_INVALID_VALUE.md) or [OP_CHECK_NULL_WITH_CONTEXT](OP_CHECK_NULL_WITH_CONTEXT.md) instead.

## Function

Records and reports an empty operator input parameter error. When a required parameter of the operator is empty, an ERROR-level log is output and error code EZ0004 is reported.

## Prototype

```cpp
OP_LOGE_WITH_INVALID_INPUT(entityName, paramName)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramName | Input | Parameter name. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: Parameter input of MyOp is required, but it is empty.
if (xDesc == nullptr) {
    OP_LOGE_WITH_INVALID_INPUT("MyOp", "input");
    return false;
}
```
