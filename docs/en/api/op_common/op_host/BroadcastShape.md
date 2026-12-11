# BroadcastShape

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:43:08.691Z pushedAt=2026-12-01T08:17:17.536Z nl=2 -->

## Function

Infers the output shape after broadcast based on the shape of the input tensor. Supports both dual-input and multi-input overloads.

## Prototype

```cpp
bool BroadcastShape(const gert::Shape* in1Shape, const gert::Shape* in2Shape, gert::Shape* outShape)
```

```cpp
bool BroadcastShape(const std::vector<const gert::Shape*>& inShapes, gert::Shape* outShape)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| in1Shape | Input | Shape of the first input tensor. |
| in2Shape | Input | Shape of the second input tensor. |
| inShapes | Input | List of shapes of all input tensors in multi-input use cases. |
| outShape | Output | Output shape after inference. |

## Return Values

bool type:

- `true`: broadcast inference succeeds.
- `false`: broadcast inference fails. The input shapes cannot be broadcast.

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Dual-input use case
auto in1Shape = context->GetInputShape(0);
auto in2Shape = context->GetInputShape(1);
auto outShape = context->GetOutputShape(0);
if (!Ops::Base::BroadcastShape(in1Shape, in2Shape, outShape)) {
    return ge::GRAPH_FAILED;
}

// Multi-input use case
std::vector<const gert::Shape*> inShapes = {context->GetInputShape(0), context->GetInputShape(1), context->GetInputShape(2)};
auto outShapeMulti = context->GetOutputShape(0);
if (!Ops::Base::BroadcastShape(inShapes, outShapeMulti)) {
    return ge::GRAPH_FAILED;
}
```
