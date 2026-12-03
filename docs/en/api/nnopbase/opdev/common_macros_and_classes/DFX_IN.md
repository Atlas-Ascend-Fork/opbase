# DFX\_IN

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:25:06.928Z pushedAt=2026-12-01T08:17:17.148Z nl=2 -->

## Function

Encapsulates the input parameters of the L2 first-phase API aclnn_Xxx_GetWorkspaceSize.

## Prototype

```cpp
DFX_IN(...)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| ... | Input | Input parameters of the L2 first-phase API on the host. It is a variable-length parameter. |

## Constraints

None

## Examples

```cpp
// Input parameters of the add operator, three in total: self, other, and alpha.
DFX_IN(self, other, alpha);
```
