# OP\_LOGE\_WITH\_INVALID\_INPUT\_DTYPE

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:48:16.831Z pushedAt=2026-12-01T08:17:17.665Z nl=2 -->

> **Note:** This API will be deprecated in December 2027. Use [OP_LOGE_FOR_INVALID_DTYPE](OP_LOGE_FOR_INVALID_DTYPE.md)/[OP_LOGE_FOR_INVALID_DTYPE_WITH_REASON](OP_LOGE_FOR_INVALID_DTYPE_WITH_REASON.md) instead.

## Function

Records and reports an operator input data type validation error. When the data type of a specified input parameter of the operator does not match the expected type, it outputs an ERROR-level log and reports the EZ0007 error code.

## Prototype

```cpp
OP_LOGE_WITH_INVALID_INPUT_DTYPE(entityName, paramName, dataDtype, expectedDtypeList)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramName | Input | Input parameter name. Supported types: const char* and std::string. |
| dataDtype | Input | Actual data type (for example, "INT32"). Supported types: const char* and std::string. |
| expectedDtypeList | Input | List of expected data types (for example, "FLOAT16, FLOAT"). Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: Input parameter x of SoftmaxV2 has incorrect dtype INT32. It should be FLOAT, FLOAT16 or BF16.
if (dtype_ != ge::DT_FLOAT && dtype_ != ge::DT_FLOAT16 && dtype_ != ge::DT_BF16) {
    OP_LOGE_WITH_INVALID_INPUT_DTYPE("SoftmaxV2", "x",
        Ops::Base::ToString(dtype_).c_str(), "FLOAT, FLOAT16 or BF16");
    return ge::GRAPH_FAILED;
}
```
