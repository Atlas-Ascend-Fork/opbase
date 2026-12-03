# aclCreateScalar

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:17:35.578Z pushedAt=2026-12-01T08:17:17.005Z nl=2 -->

## Function

Creates an aclScalar object as the input parameter for single-operator API execution.

aclScalar is a framework-defined structure used to manage and store scalar data. You can use it without learning about its internal implementation.

## Prototype

```cpp
aclScalar *aclCreateScalar(void *value, aclDataType dataType)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| value | Input | Scalar pointer on the host. Its value will be used as the scalar. |
| dataType | Input | Data type of a scalar. |

## Return Values

Success: the created aclScalar; failure: nullptr.

## Constraints

- This API must be used together with [aclDestroyScalar](aclDestroyScalar.md). They are used to create and destroy the aclScalar, respectively.
- To create multiple aclScalar objects, call [aclCreateScalarList](aclCreateScalarList.md) to store the scalar list.

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Create an aclScalar.
float alphaValue = 1.2f;
aclScalar* alpha = aclCreateScalar(&alphaValue, aclDataType::ACL_FLOAT);
...
// Use the aclScalar as input parameters for executing the single operator API.
auto ret = aclxxXxxGetWorkspaceSize(srcTensor, alpha, ..., outTensor, ..., &workspaceSize, &executor);
ret = aclxxXxx(...);
...
// Destroy the aclScalar.
ret = aclDestroyScalar(alpha);
```
