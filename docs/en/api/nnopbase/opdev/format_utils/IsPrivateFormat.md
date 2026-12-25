# IsPrivateFormat

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:33:51.138Z pushedAt=2026-12-01T08:17:17.340Z nl=2 -->

## Function

Checks whether the input format is a private format.

## Prototype

```cpp
bool IsPrivateFormat(Format format)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| format | Input | Data format to be checked. The data type is `op::Format` (`ge::Format`). |

## Return Values

If format is a private format, true is returned. Otherwise, false is returned.

## Constraints

None

## Examples

```cpp
// Return directly when the storage format of input is a private format.
void Func(const aclTensor *input) {
    if (IsPrivateFormat(input->GetStorageFormat())) {
        return;
    }
}
```
