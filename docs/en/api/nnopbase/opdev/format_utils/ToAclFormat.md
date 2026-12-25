# ToAclFormat

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:33:50.503Z pushedAt=2026-12-01T08:17:17.342Z nl=2 -->

## Function

Converts `op::Format` to `aclFormat`.

## Prototype

```cpp
aclFormat ToAclFormat(Format format)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| format | Input | Original data format `op::Format` to be converted. |

## Return Values

`aclFormat` format

## Constraints

None

## Examples

```cpp
// Obtain the aclFormat enum corresponding to FORMAT_ND.
void Func() {
    aclFormat format = ToAclFormat(op::Format::FORMAT_ND);
}
```
