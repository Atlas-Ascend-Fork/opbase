# GetViewShape

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:28:18.732Z pushedAt=2026-12-01T08:17:17.225Z nl=2 -->

## Function

Obtains `ViewShape` of an `aclTensor`. ViewShape indicates the logical shape of an `aclTensor`.

Assume that `StorageShape` and `ViewShape` of an `aclTensor` are as follows:

- If `StorageShape` is \[10, 20\], the `aclTensor` is arranged in memory with dimensions \[10, 20\].
- If `ViewShape` is \[2, 5, 20\], during operator execution, the `aclTensor` can be treated as data arranged in the shape \[2, 5, 20\].

## Prototype

```cpp
const op::Shape& GetViewShape() const
```

## Parameters

None

## Return Values

The return value is `const op::Shape&`, which references the shape information held by the tensor, for example, a three-dimensional shape: \[10, 20, 30\]. The returned reference does not extend the lifetime of the tensor. When an independent shape is required, copy it by value as shown in the example.

> **Note**: For details about `gert::Shape`, see "gert Namespace > Shape" in [Basic Data Structures and APIs](https://www.hiascend.com/en/document/redirect/CannCommunitybasicopapi).

## Constraints

None

## Examples

```cpp
void Func(const aclTensor *input) {
    auto shape = input->GetViewShape();
}
```
