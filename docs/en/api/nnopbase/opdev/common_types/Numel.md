# Numel

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:28:37.138Z pushedAt=2026-12-01T08:17:17.230Z nl=2 -->

## Function

Obtains the total number of elements in an `aclTensor`.

## Prototype

```cpp
int64_t Numel() const
```

## Parameters

None

## Return Values

Total number of elements in an `aclTensor`.

## Constraints

None

## Examples

```cpp
// Obtain the total number of elements in input.
void Func(const aclTensor *input) {
    int64_t num = input->Numel();
}
```
