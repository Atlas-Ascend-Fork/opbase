# OP\_LOGE\_FOR\_INVALID\_STRIDE

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:47:20.706Z pushedAt=2026-12-01T08:17:17.641Z nl=2 -->

## Function

Records and reports a stride validation error. When the specified parameter stride of the operator does not match the expected value, an ERROR-level log is output and the EZ0028 error code is reported.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_STRIDE(entityName, paramName, incorrectStride, correctStride)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramName | Input | Parameter name. Supported types: const char* and std::string. |
| incorrectStride | Input | Actual stride, in the format such as "[1,1,1,1]". Supported types: const char* and std::string. |
| correctStride | Input | Expected stride, in the format such as "[1,1,1,1]". Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
if (!CheckStrideValid(inputStride, expectedStride)) {
    OP_LOGE_FOR_INVALID_STRIDE("MyOp", "x", StrideToStr(inputStride).c_str(), "[1,1,1,1]");
    return ge::GRAPH_FAILED;
}
```
