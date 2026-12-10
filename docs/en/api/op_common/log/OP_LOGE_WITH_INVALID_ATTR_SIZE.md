# OP\_LOGE\_WITH\_INVALID\_ATTR\_SIZE

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:48:01.678Z pushedAt=2026-12-01T08:17:17.659Z nl=2 -->

> **Note:** This API will be deprecated in December 2027. Use [OP_LOGE_FOR_INVALID_LISTSIZE](OP_LOGE_FOR_INVALID_LISTSIZE.md)/[OP_LOGE_FOR_INVALID_LISTSIZE_WITH_REASON](OP_LOGE_FOR_INVALID_LISTSIZE_WITH_REASON.md) instead.

## Function

Records and reports an operator attribute size validation error. When the size of a specified operator attribute does not match the expected value, it outputs an ERROR-level log and reports error code EZ0003.

## Prototype

```cpp
OP_LOGE_WITH_INVALID_ATTR_SIZE(entityName, attrName, incorrectSize, correctSize)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| attrName | Input | Attribute name. Supported types: const char* and std::string. |
| incorrectSize | Input | Actual attribute size. Supported types: const char* and std::string. |
| correctSize | Input | Expected attribute size. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: Attribute strides of MyOp has incorrect size 3. It should be 4.
if (strides.size() != 4) {
    OP_LOGE_WITH_INVALID_ATTR_SIZE("MyOp", "strides", std::to_string(strides.size()), "4");
    return false;
}
```
