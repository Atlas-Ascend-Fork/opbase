# OP\_ATTR\_NAMES

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:25:55.489Z pushedAt=2026-12-01T08:17:17.165Z nl=2 -->

## Function

Encapsulates the attribute names of an AI CPU operator.

## Prototype

```cpp
OP_ATTR_NAMES::op::FVector<std::string>
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| / | Input | Attribute names of an AI CPU operator, represented as an `FVector` of type `std::string`. The default value is an empty `FVector`, that is, `OP_ATTR_NAMES()`. |

## Constraints

None

## Examples

```cpp
// Encapsulate the three attribute names of the AI CPU operator as Tindices, T, and use_locking.
OP_ATTR_NAMES({"Tindices", "T", "use_locking"});
```
