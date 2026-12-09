# SetViewShape

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:30:16.008Z pushedAt=2026-12-01T08:17:17.267Z nl=2 -->

## Function

Sets `ViewShape` of an `aclTensor`. `ViewShape` indicates the logical shape of an `aclTensor` and can be obtained by calling [GetViewShape](GetViewShape.md).

## Prototype

```cpp
void SetViewShape(const op::Shape &shape)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| shape | Input | The data type is `op::Shape` (that is, `gert::Shape`), which records a group of shape information, for example, a three-dimensional shape: [10, 20, 30]. |

## Return Values

None

## Constraints

None

## Examples

```cpp
// Set the ViewShape of input to [1, 2, 3, 4, 5].
void Func(aclTensor *input) {
    op::Shape newShape;
    for (int64_t i = 1; i <= 5; i++) {
        newShape.AppendDim(i);
    }
    input->SetViewShape(newShape);
}
```
