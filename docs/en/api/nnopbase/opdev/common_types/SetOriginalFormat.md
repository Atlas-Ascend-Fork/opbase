# SetOriginalFormat

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:29:47.195Z pushedAt=2026-12-01T08:17:17.256Z nl=2 -->

## Function

Sets the OriginFormat of an aclTensor.

`OriginFormat` is the original format of an `aclTensor` before it passes through a `transdata` node (if any).

## Prototype

```cpp
void SetOriginalFormat(op::Format format)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| format | Input | The data type is `op::Format` (that is, `ge::Format`). It is an enumeration that defines different formats, such as NCHW and ND. |

## Return Values

None

## Constraints

None

## Examples

```cpp
// Set the OriginFormat of input to the ND format.
void Func(aclTensor *input) {
    input->SetOriginalFormat(op::Format::FORMAT_ND);
}
```
