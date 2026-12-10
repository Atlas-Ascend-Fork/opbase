# OP\_LOGE\_WITH\_INVALID\_ATTR

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:48:02.440Z pushedAt=2026-12-01T08:17:17.662Z nl=2 -->

> **Note:** This API will be deprecated in December 2027. Use [OP_LOGE_FOR_INVALID_VALUE](OP_LOGE_FOR_INVALID_VALUE.md)/[OP_LOGE_FOR_INVALID_VALUE_WITH_REASON](OP_LOGE_FOR_INVALID_VALUE_WITH_REASON.md) instead.

## Function

Records and reports an operator attribute value validation error. When the specified attribute value of an operator does not match the expected value, an ERROR-level log is output and error code EZ0002 is reported.

## Prototype

```cpp
OP_LOGE_WITH_INVALID_ATTR(entityName, attrName, incorrectVal, correctVal)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| attrName | Input | Attribute name. Supported types: const char* and std::string. |
| incorrectVal | Input | Actual attribute value. Supported types: const char* and std::string. |
| correctVal | Input | Expected attribute value. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: Attribute axis of MyOp has incorrect value 3. It should be 0 or 1.
if (axis_ != "0" && axis_ != "1") {
    OP_LOGE_WITH_INVALID_ATTR("MyOp", "axis", std::to_string(axis_), "0 or 1");
    return false;
}
```
