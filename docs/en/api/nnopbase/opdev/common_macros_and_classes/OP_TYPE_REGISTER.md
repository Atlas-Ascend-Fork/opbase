# OP\_TYPE\_REGISTER

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:26:43.622Z pushedAt=2026-12-01T08:17:17.186Z nl=2 -->

## Function

Registers an L0 operator and generates its operator name and `TypeID`.

## Prototype

```cpp
OP_TYPE_REGISTER(kernelName)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| kernelName | Input | Operator name, for example, *Abs*. |

## Constraints

This macro must be used at the beginning of an L0 API.

## Examples

```cpp
namespace l0op{
OP_TYPE_REGISTER(Abs);
...
}
```
