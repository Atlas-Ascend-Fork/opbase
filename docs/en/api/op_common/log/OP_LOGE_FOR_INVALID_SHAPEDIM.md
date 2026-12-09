# OP\_LOGE\_FOR\_INVALID\_SHAPEDIM

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:46:45.639Z pushedAt=2026-12-01T08:17:17.624Z nl=2 -->

## Function

Records and reports a shape dimension validation error. When the shape dimension of a specified operator parameter does not match the expected value, an ERROR-level log is output and error code EZ0011 is reported.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_SHAPEDIM(entityName, paramName, incorrectDim, correctDim)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramName | Input | Parameter name. Supported types: const char* and std::string. |
| incorrectDim | Input | Actual dimension (for example, "3D"). Supported types: const char* and std::string. |
| correctDim | Input | Description string of the expected dimension, for example, "4D" or "less than or equal to 4". Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: Parameter x of SoftmaxV2 has incorrect shape dim 5D. It should be less than
//          or equal to 4.
if (xShape.GetDimNum() > 4) {
    std::string dimStr = std::to_string(xShape.GetDimNum()) + "D";
    OP_LOGE_FOR_INVALID_SHAPEDIM("SoftmaxV2", "x", dimStr.c_str(),
        "less than or equal to 4");
    return ge::GRAPH_FAILED;
}
```
