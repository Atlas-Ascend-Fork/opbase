# OP\_INPUT

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:26:18.177Z pushedAt=2026-12-01T08:17:17.175Z nl=2 -->

## Function

Encapsulates the inputs aclTensor and aclTensorList of the operator.

## Prototype

```cpp
OP_INPUT(x...)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| x... | Input | The input aclTensor and aclTensorList. |

## Constraints

If the operator contains non-aclTensor and non-aclTensorList input parameters, call `aclOpExecutor::ConvertToTensor` to convert the parameters to aclTensor.

## Examples

```cpp
// Encapsulate the two input parameters of the operator, self and other.
OP_INPUT(self, other);
```
