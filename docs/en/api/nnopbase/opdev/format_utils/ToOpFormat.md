# ToOpFormat

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:34:07.525Z pushedAt=2026-12-01T08:17:17.345Z nl=2 -->

## Function

Converts `aclFormat` to `op::Format`.

## Prototype

```cpp
Format ToOpFormat(aclFormat format)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| format | Input | Original data format `aclFormat` to be converted. |

## Return Values

`op::Format` type

## Constraints

None

## Examples

```cpp
// Obtain the Format enumeration corresponding to ACL_FORMAT_ND.
void Func() {
    Format format = ToOpFormat(ACL_FORMAT_ND);
}
```
