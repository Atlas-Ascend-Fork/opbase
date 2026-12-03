# OP\_OPTION

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:26:43.512Z pushedAt=2026-12-01T08:17:17.183Z nl=2 -->

## Function

Encapsulates the precision mode of an operator.

## Prototype

```cpp
OP_OPTION(x...)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| x... | Input | Precision mode of the operator. For details about the values, see [OpImplMode](OpImplMode.md). |

## Constraints

None

## Examples

```cpp
// Set the precision mode of the encapsulated operator to high precision mode.
OP_OPTION(IMPL_MODE_HIGH_PRECISION);
```
