# OP\_LOGE\_FOR\_INVALID\_SHAPEDIMS\_WITH\_REASON

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:46:48.613Z pushedAt=2026-12-01T08:17:17.627Z nl=2 -->

## Function

Records and reports shape dimension validation errors for multiple parameters (with reason descriptions). When the shape dimensions of multiple operator parameters are incorrect, an ERROR-level log (including the specific reason) is output and error code EZ0013 is reported.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_SHAPEDIMS_WITH_REASON(entityName, paramNames, incorrectDims, reason)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramNames | Input | List of parameter names. Supported types: const char* and std::string. |
| incorrectDims | Input | List of actual dimensions. Supported types: const char* and std::string. |
| reason | Input | Description of the error reason. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: Parameters dy, cos and sin of RotaryPositionEmbeddingGrad have incorrect shape dims
//          3, 4 and 4. Reason: The numbers of dimensions of input dy, cos and sin should all be 3D or 4D.
if (dyDimNum != expectedDim || cosDimNum != expectedDim || sinDimNum != expectedDim) {
    std::string dimMsg = std::to_string(dyDimNum) + ", " + std::to_string(cosDimNum) +
        " and " + std::to_string(sinDimNum);
    OP_LOGE_FOR_INVALID_SHAPEDIMS_WITH_REASON("RotaryPositionEmbeddingGrad",
        "dy, cos and sin", dimMsg.c_str(),
        "The numbers of dimensions of input dy, cos and sin should all be 3D or 4D.");
    return ge::GRAPH_FAILED;
}
```
