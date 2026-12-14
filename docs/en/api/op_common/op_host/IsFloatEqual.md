# IsFloatEqual

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:49:36.471Z pushedAt=2026-12-01T08:17:17.702Z nl=2 -->

## Function

Checks if two `float` or `double` values are approximately equal.

## Prototype

```cpp
template <typename T>
auto IsFloatEqual(T a, T b) -> typename std::enable_if<std::is_floating_point<T>::value, bool>::type
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| a | Input | Value to be compared. The data type can be `float` or `double`. |
| b | Input | Value to be compared. The data type can be `float` or `double`. |

## Return Values

For two finite values, returns **true** if their absolute difference is less than or equal to `std::numeric_limits<T>::epsilon()` and **false** otherwise. If either input is NaN, returns **false**.

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
float delta;
if (op.GetAttr("delta", delta) == ge::GRAPH_FAILED) {
    std::string err_msg = GetInputInvalidErrMsg("delta");
    VECTOR_INFER_SHAPE_INNER_ERR_REPORT(TbeGetName(op), err_msg);
    return GRAPH_FAILED;
}
if (IsFloatEqual(delta, 0.0f)) {
    std::string expected_value = ConcatString("not equal to 0");
    std::string err_msg = GetAttrValueErrMsg("delta", ConcatString("delta"), expected_value);
    VECTOR_INFER_SHAPE_INNER_ERR_REPORT(TbeGetName(op), err_msg);
    return GRAPH_FAILED;
}
```
