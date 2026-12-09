# OP\_LOGE\_FOR\_INVALID\_DTYPE

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:45:33.169Z pushedAt=2026-12-01T08:17:17.594Z nl=2 -->

## Function

Records and reports a parameter data type validation error. When the data type of a specified operator parameter does not match the expected type, an ERROR-level log is output and error code EZ0019 is reported.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_DTYPE(entityName, paramName, incorrectDtype, correctDtype)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramName | Input | Parameter name. Supported types: const char* and std::string. |
| incorrectDtype | Input | Actual data type (for example, "INT32"). Supported types: const char* and std::string. |
| correctDtype | Input | Expected data type (for example, "FLOAT16"). Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output: Parameter softmax of SoftmaxGrad has incorrect dtype INT32. It should be
//          FLOAT, FLOAT16 or BF16.
if (dtype_ != ge::DT_FLOAT && dtype_ != ge::DT_FLOAT16 && dtype_ != ge::DT_BF16) {
    OP_LOGE_FOR_INVALID_DTYPE("SoftmaxGrad", "softmax",
        Ops::Base::ToString(dtype_).c_str(), "FLOAT, FLOAT16 or BF16");
    return ge::GRAPH_FAILED;
}
```
