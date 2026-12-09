# OP\_OUTPUT

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:26:38.882Z pushedAt=2026-12-01T08:17:17.180Z nl=2 -->

## Function

Encapsulates an operator's outputs, including both `aclTensor` and `aclTensorList`.

## Prototype

```cpp
OP_OUTPUT(x...)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| x... | Output | aclTensor and aclTensorList output by the operator. |

## Constraints

If an operator's output is neither `aclTensor` nor `aclTensorList`, call `aclOpExecutor::ConvertToTensor` to convert it to `aclTensor`.

## Examples

```cpp
// Encapsulate one output parameter of the operator, addOut.
OP_OUTPUT(addOut);
```
