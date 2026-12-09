# OP\_LOGE\_FOR\_INVALID\_DTYPES\_WITH\_REASON

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:45:42.818Z pushedAt=2026-12-01T08:17:17.597Z nl=2 -->

## Function

Records and reports a data type validation error for multiple parameters, with a reason. When the data types of multiple operator parameters are incorrect, it outputs an ERROR-level log that includes the specific reason and reports error code EZ0021.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_DTYPES_WITH_REASON(entityName, paramNames, incorrectDtypes, reason)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramNames | Input | List of parameter names. Supported types: const char* and std::string. Multiple names are concatenated into a single string in a self-defined format (for example, "x and y"). |
| incorrectDtypes | Input | List of actual data types. Supported types: const char* and std::string. |
| reason | Input | Description of the error reason. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: Parameters cos and dy of RotaryPositionEmbeddingGrad have incorrect dtypes
//          FLOAT16 and FLOAT32. Reason: The dtypes of input cos and input dy should be the same.
if (cosDtype != dyDtype) {
    std::string dtypeMsg = Ops::Base::ToString(cosDtype) + " and " + Ops::Base::ToString(dyDtype);
    OP_LOGE_FOR_INVALID_DTYPES_WITH_REASON("RotaryPositionEmbeddingGrad", "cos and dy",
        dtypeMsg.c_str(), "The dtypes of input cos and input dy should be the same.");
    return ge::GRAPH_FAILED;
}
```
