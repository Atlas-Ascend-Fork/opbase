# GetPrimaryFormat

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:33:45.176Z pushedAt=2026-12-01T08:17:17.335Z nl=2 -->

## Function

Obtains the root format, during which the C0 information is removed and only the format information is retained. For example, converts FORMAT\_FRACTAL\_Z\_C04 into FORMAT\_FRACTAL\_Z.

## Prototype

```cpp
int32_t GetPrimaryFormat(int32_t format)
```

```cpp
Format GetPrimaryFormat(Format format)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| format | Input | Original data format. |

## Return Values

Format after the C0 information is removed.

## Constraints

None

## Examples

```cpp
// Return when the storage format of input is fractal z.
void Func(const aclTensor *input) {
    if (GetPrimaryFormat(input->GetStorageFormat()) == op::Format::FORMAT_FRACTAL_Z){
        return;
    }
}
```
