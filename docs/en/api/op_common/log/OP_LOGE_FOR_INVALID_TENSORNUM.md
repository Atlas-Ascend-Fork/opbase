# OP\_LOGE\_FOR\_INVALID\_TENSORNUM

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:47:31.737Z pushedAt=2026-12-01T08:17:17.643Z nl=2 -->

## Function

Records and reports a parameter tensor count validation error. When the tensor count of a specified operator parameter does not match the expected value, an ERROR-level log is output and error code EZ0022 is reported.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_TENSORNUM(entityName, paramName, incorrectNum, correctNum)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramName | Input | Parameter name. Supported types: const char* and std::string. |
| incorrectNum | Input | Actual tensor count. int64_t type. |
| correctNum | Input | Description string of the expected tensor quantity, for example, "within the range [1, 950]" or "at least 1". Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: Parameter instance of Foreach has invalid tensor num 1000.
//          It should be within the range [1, 950].
if (tensorCount > MAX_COUNT || tensorCount <= 0) {
    OP_LOGE_FOR_INVALID_TENSORNUM("Foreach", "instance",
        static_cast<int64_t>(tensorCount),
        ("within the range [1, " + std::to_string(MAX_COUNT) + "]").c_str());
    return ge::GRAPH_FAILED;
}
```
