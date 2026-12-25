# SetViewFormat

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:30:10.418Z pushedAt=2026-12-01T08:17:17.264Z nl=2 -->

## Function

Sets `ViewFormat` of an `aclTensor`. `ViewFormat` indicates the logical format of an `aclTensor`.

## Prototype

```cpp
void SetViewFormat(op::Format format)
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
// Set the ViewFormat of input to ND format.
void Func(aclTensor *input) {
    input->SetViewFormat(op::Format::FORMAT_ND);
}
```
