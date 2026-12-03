# Reshape

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:35:55.876Z pushedAt=2026-12-01T08:17:17.385Z nl=2 -->

## Applicable Products

<!-- npu="950" id1 -->
- Ascend 950PR&950DT products: Not supported
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3 products: Supported
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2 products: Supported
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2 inference products: Supported
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas inference products: Supported
<!-- end id5 -->
<!-- npu="910" id6 -->
- Atlas training products: Supported
<!-- end id6 -->

## Function

This function does not change the tensor data. It only converts the `shape` of the input tensor x into its second parameter `shape`.

## Prototype

```cpp
const aclTensor *Reshape(const aclTensor *x, const op::Shape &shape, aclOpExecutor *executor)
```

```cpp
const aclTensor *Reshape(const aclTensor *x, const aclIntArray *shape, aclOpExecutor *executor)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| x | Input | Input tensor to be converted. The data type and data format are not limited. The input must be contiguous memory data. |
| shape | Input | Target shape after conversion. It supports aclIntArray* and op::Shape (that is, gert::Shape) types. The data type and data format are not limited. |
| executor | Input | Op executor that contains the operator computation flow. |

## Return Values

If the Reshape conversion is successful, an aclTensor with the target shape information is returned to the caller. If it fails, nullptr is returned.

## Constraints

- The prerequisite for a successful Reshape conversion is that the ShapeSize of x must be equal to the ShapeSize of the second parameter `shape`. An example is as follows: shape of A is \(1, 3, 256, 256\), so the ShapeSize of A is 1\*3\*256\*256.
- Conversion to an empty tensor is not supported. An empty tensor is one whose shape contains 0.

## Examples

```cpp
void Func(const aclTensor *x, const op::Shape &shape, aclOpExecutor *executor) {
    auto ret = l0op::Reshape(x, shape, executor);
    return;
}
```
