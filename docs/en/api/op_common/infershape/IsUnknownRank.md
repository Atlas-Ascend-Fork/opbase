# IsUnknownRank

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:43:55.569Z pushedAt=2026-12-01T08:17:17.551Z nl=2 -->

## Function

Checks if an input shape is of unknown rank in graph mode.

## Prototype

```cpp
bool IsUnknownRank(const gert::Shape &shape)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| shape | Input | Input shape to be checked. |

## Return Values

Return type: `bool`

- **true**: The input shape is of unknown rank.
- **false**: The input shape is not of unknown rank.

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
auto in_shape = context->GetInputShape(0);  // 0 indicates the first input parameter.
OP_CHECK_NULL_WITH_CONTEXT(context, in_shape);
auto out_shape = context->GetOutputShape(0);
OP_CHECK_NULL_WITH_CONTEXT(context, out_shape);
// Check whether the input tensor shape is unknown rank. If so, set the output tensor shape to unknown rank.
if (Ops::Base::IsUnknownRank(*in_shape)) {
    Ops::Base::SetUnknownRank(*out_shape);
}
```
