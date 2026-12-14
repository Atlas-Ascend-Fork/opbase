# SetUnknownShape

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:44:11.999Z pushedAt=2026-12-01T08:17:17.559Z nl=2 -->

## Function

Sets the rank of the specified shape and marks each dimension length as unknown in graph mode (commonly used to set an output shape to unknown).

## Prototype

```cpp
void SetUnknownShape(int64_t rank, gert::Shape &shape)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| rank | Input | Sets the dimension of shape. |
| shape | Output | The shape is set to a known rank, with each dimension length marked as unknown. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
auto in_shape = context->GetInputShape(0);
OP_CHECK_NULL_WITH_CONTEXT(context, in_shape);
auto out_shape = context->GetOutputShape(0);
OP_CHECK_NULL_WITH_CONTEXT(context, out_shape);

if (Ops::Base::IsUnknownShape(*in_shape)) {
    Ops::Base::SetUnknownShape(in_shape->GetDimNum(), *out_shape);
}
```
