# OP\_LOGE\_FOR\_INVALID\_SHAPE

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:46:28.621Z pushedAt=2026-12-01T08:17:17.618Z nl=2 -->

## Function

Records and reports parameter shape validation errors. When the specified parameter shape of an operator does not match the expected shape, an ERROR-level log is output and error code EZ0008 is reported.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_SHAPE(entityName, paramName, incorrectShape, correctShape)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramName | Input | Parameter name. Supported types: const char* and std::string. |
| incorrectShape | Input | Actual shape, in the format "[1,128,128]". Supported types: const char* and std::string. |
| correctShape | Input | Expected shape, in the format "[1,256,256]". Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: Parameter y of Ger has incorrect shape [128]. It should be [32,64].
if (yShape.GetDimNum() != 2) {
    std::string incorrectShape = Ops::Base::ToString(yShape);
    OP_LOGE_FOR_INVALID_SHAPE("Ger", "y", incorrectShape.c_str(), "[32,64]");
    return ge::GRAPH_FAILED;
}
```
