# OP\_LOGE\_WITH\_INVALID\_INPUT\_FORMAT

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:48:27.332Z pushedAt=2026-12-01T08:17:17.668Z nl=2 -->

> **Note:** This API will be deprecated in December 2027. Use [OP_LOGE_FOR_INVALID_FORMAT](OP_LOGE_FOR_INVALID_FORMAT.md)/[OP_LOGE_FOR_INVALID_FORMAT_WITH_REASON](OP_LOGE_FOR_INVALID_FORMAT_WITH_REASON.md) instead.

## Function

Records and reports an operator input format validation error. When the format of a specified input parameter of the operator does not match the expected format, an ERROR-level log is output and the EZ0006 error code is reported.

## Prototype

```cpp
OP_LOGE_WITH_INVALID_INPUT_FORMAT(entityName, paramName, dataFormat, expectedFormatList)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramName | Input | Input parameter name. Supported types: const char* and std::string. |
| dataFormat | Input | Actual data format (for example, "NHWC"). Supported types: const char* and std::string. |
| expectedFormatList | Input | String of expected formats. Multiple formats are concatenated into a single string, for example, "NCHW, NCDHW" or "NCHW or NHWC". Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: Input parameter x of ResizeBilinearV2 has incorrect format ND. It should be NCHW or NHWC.
if (format_ != NCHW && format_ != NHWC) {
    OP_LOGE_WITH_INVALID_INPUT_FORMAT("ResizeBilinearV2", "x",
        Ops::Base::ToString(format_).c_str(), "NCHW or NHWC");
    return ge::GRAPH_FAILED;
}
```
