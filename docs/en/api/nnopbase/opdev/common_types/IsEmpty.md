# IsEmpty

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:28:40.883Z pushedAt=2026-12-01T08:17:17.232Z nl=2 -->

## Function

Determines whether an `aclTensor` is an empty tensor.

## Prototype

```cpp
bool IsEmpty() const
```

## Parameters

None

## Return Values

Returns `true` if an `aclTensor` is an empty tensor. Otherwise, returns `false`.

## Constraints

None

## Examples

```cpp
// Return if input is an empty tensor. Otherwise, obtain its data type.
void Func(const aclTensor *input) {
    if (input->IsEmpty()) {
        return;
    }
    op::DataType dataType = input->GetDataType();
}
```
