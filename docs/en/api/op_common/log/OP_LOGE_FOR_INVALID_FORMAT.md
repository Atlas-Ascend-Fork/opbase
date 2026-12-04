# OP\_LOGE\_FOR\_INVALID\_FORMAT

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:45:49.625Z pushedAt=2026-12-01T08:17:17.602Z nl=2 -->

## Function

Records and reports a parameter format validation error. When the specified parameter format of an operator does not match the expected format, it outputs an ERROR-level log and reports error code EZ0017.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_FORMAT(entityName, paramName, incorrectFormat, correctFormat)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramName | Input | Parameter name. Supported types: const char* and std::string. |
| incorrectFormat | Input | Actual format (for example, "NHWC"). Supported types: const char* and std::string. |
| correctFormat | Input | Expected format (for example, "NCHW"). Supported types: const char* and std::string. To describe multiple formats, concatenate them into a single string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: Parameter x of ResizeBilinearV2 has incorrect format ND. It should be
//          NCHW or NHWC.
if (format_ != ge::FORMAT_NCHW && format_ != ge::FORMAT_NHWC) {
    OP_LOGE_FOR_INVALID_FORMAT("ResizeBilinearV2", "x",
        Ops::Base::ToString(format_).c_str(), "NCHW or NHWC");
    return ge::GRAPH_FAILED;
}
```
