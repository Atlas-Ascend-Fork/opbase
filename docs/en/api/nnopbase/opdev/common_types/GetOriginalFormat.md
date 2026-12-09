# GetOriginalFormat

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:27:52.240Z pushedAt=2026-12-01T08:17:17.208Z nl=2 -->

## Function

Obtains `OriginFormat` of an `aclTensor`.

`OriginFormat` is the original format of an `aclTensor` before it passes through a `transdata` node (if any).

## Prototype

```cpp
op::Format GetOriginalFormat() const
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
    auto format = input->GetOriginalFormat();
}
```
