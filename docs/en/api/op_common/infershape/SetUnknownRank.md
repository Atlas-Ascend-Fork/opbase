# SetUnknownRank

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:44:09.715Z pushedAt=2026-12-01T08:17:17.556Z nl=2 -->

## Function

Sets the output tensor's shape to unknown rank if the input tensor has an unknown rank in graph mode.

## Prototype

```cpp
void SetUnknownRank(gert::Shape &shape)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| shape | Output | Shape of the output tensor. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
auto in_shape = context->GetInputShape(0);  // 0 represents the first input parameter.
OP_CHECK_NULL_WITH_CONTEXT(context, in_shape);
auto out_shape = context->GetOutputShape(0);  // 0 represents the first output parameter.
OP_CHECK_NULL_WITH_CONTEXT(context, out_shape);

// Determine whether the input tensor shape is unknown rank. If so, set the output tensor shape to unknown rank.
if (Ops::Base::IsUnknownRank(*in_shape)) {
    Ops::Base::SetUnknownRank(*out_shape);
}
```
