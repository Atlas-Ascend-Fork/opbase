# GetViewFormat

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:28:15.725Z pushedAt=2026-12-01T08:17:17.222Z nl=2 -->

## Function

Obtains the ViewFormat of an aclTensor. ViewFormat is the logical format of the aclTensor.

## Prototype

```cpp
op::Format GetViewFormat() const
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
    auto format = input->GetViewFormat();
}
```
