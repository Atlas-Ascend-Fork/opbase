# BroadcastInferShape

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:41:16.102Z pushedAt=2026-12-01T08:17:17.502Z nl=2 -->

## Function

Infers the broadcast shape for two shapes that meet the broadcast relationship. For details about the broadcasting rules, see [NumPy](https://numpy.org/doc/stable/user/basics.broadcasting.html). For example, the broadcast shape of \[1, 10\] and \[2, 1\] is \[2, 10\].

## Prototype

```cpp
bool BroadcastInferShape(const op::Shape &self, const op::Shape &other, op::Shape &broadcastShape)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| self | Input | First shape. |
| other | Input | Second shape. |
| broadcastShape | Output | Inferred shape for `self` and `other` after broadcast. |

## Return Values

**true** is returned if `self` and `other` satisfy broadcasting rules. Otherwise, **false** is returned.

## Constraints

None

## Examples

```cpp
// Create two Shape objects with shapes [2, 1] and [2, 10], and obtain the broadcast shape.
void Func() {
    op::Shape shapeA;
    shapeA.AppendDim(2);
    shapeA.AppendDim(1);
    op::Shape shapeB;
    shapeB.AppendDim(2);
    shapeB.AppendDim(10);
    op::Shape shapeBrc;
    bool isBrc = BroadcastInferShape(shapeA, shapeB, shapeBrc);
}
```
