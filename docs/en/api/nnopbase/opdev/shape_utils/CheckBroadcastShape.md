# CheckBroadcastShape

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:41:19.102Z pushedAt=2026-12-01T08:17:17.505Z nl=2 -->

## Function

Checks if two tensor shapes satisfy broadcasting rules. For details about the rules, see the [NumPy](https://numpy.org/doc/stable/user/basics.broadcasting.html) official website. For example, \[2, 1\] and \[2, 10\] satisfy the rules, but \[2, 2\] and \[2, 10\] do not.

## Prototype

```cpp
bool CheckBroadcastShape(const op::Shape &self, const op::Shape &other)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| self | Input | First set of shape. |
| other | Input | Second set of shape. |

## Return Values

**true** is returned if `self` and `other` satisfy broadcasting rules. Otherwise, **false** is returned.

## Constraints

None

## Examples

```cpp
// Create two Shape objects with shapes [2, 1] and [2, 10], and check whether the two shapes satisfy the broadcasting rules.
void Func() {
    op::Shape shapeA;
    shapeA.AppendDim(2);
    shapeA.AppendDim(1);
    op::Shape shapeB;
    shapeB.AppendDim(2);
    shapeB.AppendDim(10);
    bool isBrc = CheckBroadcastShape(shapeA, shapeB);
}
```
