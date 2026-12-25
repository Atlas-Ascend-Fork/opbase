# AllocTensorList

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:39:22.532Z pushedAt=2026-12-01T08:17:17.462Z nl=2 -->

## Function

This function is a member function of the aclOpExecutor class. It allocates an aclTensorList and specifies the aclTensor objects contained in it.

## Prototype

```cpp
aclTensorList *AllocTensorList(const aclTensor *const *tensors, uint64_t size)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| tensors | Input | Source data, which is used to initialize aclTensorList. |
| size | Input | Number of elements in the source data. |

## Return Values

Success: allocated aclTensorList object. Failure: nullptr.

## Constraints

The input pointer cannot be null.

## Examples

```cpp
// Initialize five aclTensor objects and assemble them into an aclTensorList.
void Func(aclOpExecutor *executor) {
    op::Shape newShape;
    for (int64_t i = 1; i <= 5; i++) {
        newShape.AppendDim(i);
    }
    std::vector<aclTensor *> tensors;
    for (int64_t i = 1; i <= 5; i++) {
        aclTensor *tensor = executor->AllocTensor(newShape, op::DataType::DT_INT64, op::Format::FORMAT_ND);
        tensors.push_back(tensor);
    }
    aclTensorList *tensorList = executor->AllocTensorList(tensors.data(), tensors.size());
}
```
