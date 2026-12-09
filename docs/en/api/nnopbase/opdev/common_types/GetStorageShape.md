# GetStorageShape

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:28:16.687Z pushedAt=2026-12-01T08:17:17.219Z nl=2 -->

## Function

Obtains `StorageShape` of an `aclTensor`.

StorageShape indicates the actual layout of the aclTensor in memory, that is, the actual shape format of OriginShape at runtime.

## Prototype

```cpp
const op::Shape& GetStorageShape() const
```

## Parameters

None

## Return Values

The return value is `const op::Shape&`, which references the shape information held by the tensor, for example, a three-dimensional shape: [10, 20, 30]. The returned reference does not extend the lifetime of the tensor. To obtain an independent shape, copy it by value as shown in the example.

> **Note**: For details about `gert::Shape`, see "gert Namespace > Shape" in [Basic Data Structures and APIs](https://www.hiascend.com/en/document/redirect/CannCommunitybasicopapi).

## Constraints

None

## Examples

```cpp
void Func(const aclTensor *input) {
    auto shape = input->GetStorageShape();
}
```
