# OP\_LOGE\_WITH\_INVALID\_INPUT\_SHAPESIZE

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:48:29.169Z pushedAt=2026-12-01T08:17:17.673Z nl=2 -->

> **Note:** This API will be deprecated in December 2027. Use [OP_LOGE_FOR_INVALID_SHAPESIZE](OP_LOGE_FOR_INVALID_SHAPESIZE.md)/[OP_LOGE_FOR_INVALID_SHAPESIZE_WITH_REASON](OP_LOGE_FOR_INVALID_SHAPESIZE_WITH_REASON.md) instead.

## Function

Records and reports an operator input shape size validation error. When the shape size (total number of elements) of a specified operator input does not match the expected value, an ERROR-level log is output and the EZ0005 error code is reported.

## Prototype

```cpp
OP_LOGE_WITH_INVALID_INPUT_SHAPESIZE(entityName, index, incorrectSize, correctSize)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| index | Input | Input tensor index (starting from 0), of the int type. |
| incorrectSize | Input | Actual shape size. Supported types: const char* and std::string. |
| correctSize | Input | Expected shape size. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: The 0th input of MyOp has incorrect shape size 1024. It should be 2048.
if (xShape.GetShapeSize() != 2048) {
    OP_LOGE_WITH_INVALID_INPUT_SHAPESIZE("MyOp", 0,
        std::to_string(xShape.GetShapeSize()), "2048");
    return false;
}
```
