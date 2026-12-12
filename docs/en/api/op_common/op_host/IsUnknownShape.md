# IsUnknownShape

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:43:59.652Z pushedAt=2026-12-01T08:17:17.553Z nl=2 -->

## Function

Checks whether at least one axis of the input shape has an indeterminate length (-1) in graph mode.

## Prototype

```cpp
bool IsUnknownShape(const gert::Shape &shape)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| shape | Input | Input shape to be checked. |

## Return Values

Return type: `bool`

- `true`: At least one axis of the input shape has an indeterminate length (-1).
- `false`: No axis of the input shape has an indeterminate length (-1).

For example, `true` is returned when the shape is `[-1, 4]`, and `false` is returned when the shape is `[3, 4]`. An unknown rank is determined separately by [IsUnknownRank](IsUnknownRank.md).

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
constexpr size_t IN_X_IDX = 0; // Input index constant. Use the input definition of your operator in actual use.
const gert::Shape* inputShape = context->GetInputShape(IN_X_IDX);
OP_CHECK_NULL_WITH_CONTEXT(context, inputShape);
if (Ops::Base::IsUnknownShape(*inputShape)) {
    output_y_shape->SetDimNum(input_dim_num);
}
```
