# GetStorageFormat

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:27:53.648Z pushedAt=2026-12-01T08:17:17.214Z nl=2 -->

## Function

Obtains `StorageFormat` of an `aclTensor`.

`StorageFormat` specifies how an `aclTensor` is arranged in memory, such as NCHW or ND.

## Prototype

```cpp
op::Format GetStorageFormat() const
```

## Parameters

None

## Return Values

`op::Format` (also known as `ge::Format`). It is an enumeration that defines different formats, such as NCHW and ND.

> **Note**: For details about `ge::Format`, see "ge Namespace > Format" in [Basic Data Structures and APIs](https://www.hiascend.com/en/document/redirect/CannCommunitybasicopapi).

## Constraints

None

## Examples

```cpp
void Func(const aclTensor *input) {
    auto format = input->GetStorageFormat();
}
```
