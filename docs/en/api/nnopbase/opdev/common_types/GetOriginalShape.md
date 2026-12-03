# GetOriginalShape

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:27:51.281Z pushedAt=2026-12-01T08:17:17.211Z nl=2 -->

## Function

Obtains `OriginShape` of an `aclTensor`.

`OriginShape` is the original shape of an `aclTensor` before it passes through a `transdata` node (if any), that is, the mathematical description of the tensor's shape.

## Prototype

```cpp
const op::Shape& GetOriginalShape() const
```

## Parameters

None

## Return Values

The return value is `const op::Shape&`, which references the shape information held by the tensor, for example, a three-dimensional shape: \[10, 20, 30\]. The returned reference does not extend the lifetime of the tensor. If an independent shape is required, copy it by value as shown in the example.

> **Note**: For details about `gert::Shape`, see "gert Namespace > Shape" in [Basic Data Structures and APIs](https://www.hiascend.com/en/document/redirect/CannCommunitybasicopapi).

## Constraints

None

## Examples

```cpp
void Func(const aclTensor *input) {
    auto shape = input->GetOriginalShape();
}
```
