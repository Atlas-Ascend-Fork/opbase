# ToContiguousStrides

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:41:38.988Z pushedAt=2026-12-01T08:17:17.513Z nl=2 -->

## Function

Derives stride information from the given shape by following the contiguous memory layout rule. For example, if the shape is [10, 20, 30], the derived stride is [600, 30, 1].

## Prototype

```cpp
void ToContiguousStrides(const op::Shape &shape, op::Strides &strides)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| shape | Input | Shape information, for example, a three-dimensional shape: [10, 20, 30]. |
| strides | Output | A set of stride information, for example, the stride of a three-dimensional shape: [600, 30, 1]. |

## Return Values

None

## Constraints

None

## Examples

```cpp
// Create a Shape object with shape information [1, 2, 3, 4, 5] and generate its stride data.
void Func() {
    op::Shape newShape;
    for (int64_t i = 1; i <= 5; i++) {
        newShape.AppendDim(i);
    }
    op::Strides strides;
    ToContiguousStrides(newShape, strides);
}
```
