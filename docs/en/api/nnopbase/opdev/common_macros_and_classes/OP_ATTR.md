# OP\_ATTR

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:26:14.810Z pushedAt=2026-12-01T08:17:17.172Z nl=2 -->

## Function

Encapsulates attribute parameters of an operator.

## Prototype

```cpp
OP_ATTR(x...)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| x... | Input | Operator attribute parameters (attribute parameters in the operator prototype). |

## Constraints

None

## Examples

```cpp
// Encapsulate the operator's two attribute parameters, dstType and sqrtMode.
OP_ATTR(dstType, sqrtMode);
```
