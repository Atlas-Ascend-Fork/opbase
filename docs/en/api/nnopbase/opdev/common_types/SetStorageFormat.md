# SetStorageFormat

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:30:01.109Z pushedAt=2026-12-01T08:17:17.261Z nl=2 -->

## Function

Sets `StorageFormat` of an `aclTensor`.

`StorageFormat` specifies how an `aclTensor` is arranged in memory, such as NCHW or ND.

## Prototype

```cpp
void SetStorageFormat(op::Format format)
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
// Set the StorageFormat of input to ND format.
void Func(aclTensor *input) {
    input->SetStorageFormat(op::Format::FORMAT_ND);
}
```
