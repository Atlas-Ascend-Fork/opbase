# OP\_LOGE\_FOR\_INVALID\_LISTSIZE

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:46:14.818Z pushedAt=2026-12-01T08:17:17.613Z nl=2 -->

## Function

Records and reports a parameter list size validation error. When the size (number of elements) of a specified parameter list of an operator does not match the expected value, an ERROR-level log is output and error code EZ0025 is reported.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_LISTSIZE(entityName, paramName, incorrectSize, correctSize)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramName | Input | Parameter name. Supported types: const char* and std::string. |
| incorrectSize | Input | Actual list size. Supported types: const char* and std::string. |
| correctSize | Input | Expected list size. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: Parameter axes of SoftmaxV2 has incorrect element nums 2. It should be 1.
if (axes->GetSize() != 1) {
    OP_LOGE_FOR_INVALID_LISTSIZE("SoftmaxV2", "axes",
        std::to_string(axes->GetSize()), "1");
    return ge::GRAPH_FAILED;
}
```
