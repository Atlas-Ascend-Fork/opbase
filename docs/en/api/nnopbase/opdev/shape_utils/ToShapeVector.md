# ToShapeVector

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:41:48.985Z pushedAt=2026-12-01T08:17:17.518Z nl=2 -->

## Function

Extracts the dimension information from the input Shape object into an FVector object.

## Prototype

```cpp
op::ShapeVector ToShapeVector(const op::Shape &shape)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| shape | Input | Shape information, for example, a three-dimensional shape: [10, 20, 30]. |

## Return Values

Returns a [ShapeVector](../1_opdev_api_introduction.md#shapevector) object that stores the shape size of each dimension.

## Constraints

None

## Examples

```cpp
// Create a Shape object with shape information [1, 2, 3, 4, 5] and convert it to FVector.
void Func() {
    op::Shape newShape;
    for (int64_t i = 1; i <= 5; i++) {
        newShape.AppendDim(i);
    }
    auto shapeVec = ToShapeVector(newShape);
}
```
