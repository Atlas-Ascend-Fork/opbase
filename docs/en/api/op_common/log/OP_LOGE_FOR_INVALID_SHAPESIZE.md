# OP\_LOGE\_FOR\_INVALID\_SHAPESIZE

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:47:10.307Z pushedAt=2026-12-01T08:17:17.635Z nl=2 -->

## Function

Records and reports a parameter shape size validation error. When the shape size (total number of elements) of a specified operator parameter does not match the expected value, it outputs an ERROR-level log and reports the EZ0014 error code.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_SHAPESIZE(entityName, paramName, incorrectSize, correctSize)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramName | Input | Parameter name. Supported types: const char* and std::string. |
| incorrectSize | Input | Actual shape size (total number of elements). Supported types: const char* and std::string. |
| correctSize | Input | Description string of the expected shape size, for example, "> 0" or "144". Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: Parameter group_index of SwigluMxQuantWithDualAxis has incorrect shape size 0.
//          It should be > 0.
if (groupIndexShape.GetShapeSize() == 0) {
    OP_LOGE_FOR_INVALID_SHAPESIZE("SwigluMxQuantWithDualAxis", "group_index",
        std::to_string(groupIndexShape.GetShapeSize()), "> 0");
    return ge::GRAPH_FAILED;
}
```
