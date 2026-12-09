# CheckOverflows

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:27:23.008Z pushedAt=2026-12-01T08:17:17.200Z nl=2 -->

## Function

Checks whether overflow occurs in the scalar stored in aclScalar.

## Prototype

```cpp
template<typename to> bool CheckOverflows() const
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| to | Input | Destination data type for converting aclScalar to determine whether overflow occurs. |

## Return Values

If overflow occurs, `true` is returned. Otherwise, `false` is returned.

## Constraints

None

## Examples

```cpp
// Determine whether overflow occurs when converting input to fp16 and int16.
void Func(const aclScalar *input) {
    if (input->CheckOverflows<fp16_t>()) {
        return;
    }
    if (input->CheckOverflows<int16_t>()) {
        return;
    }
}
```
