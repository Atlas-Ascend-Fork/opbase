# OP\_WORKSPACE

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:27:00.921Z pushedAt=2026-12-01T08:17:17.191Z nl=2 -->

## Function

Encapsulates the workspace parameter explicitly specified by the operator.

## Prototype

```cpp
OP_WORKSPACE(x...)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| x... | Input | Workspace parameter of the operator, indicating the device memory required for operator computation. The aclTensor or aclTensorList type is supported. |

## Constraints

None

## Examples

```cpp
// Encapsulate the workspace parameter a of the operator.
OP_WORKSPACE(a);
```
