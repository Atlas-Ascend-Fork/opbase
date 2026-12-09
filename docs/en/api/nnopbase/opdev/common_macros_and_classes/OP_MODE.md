# OP\_MODE

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:26:22.609Z pushedAt=2026-12-01T08:17:17.178Z nl=2 -->

## Function

Encapsulates an operator's execution mode, specifically whether the HF32 data type is enabled during computation.

## Prototype

```cpp
OP_MODE(x...)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| x... | Input | Operator's execution mode. For details, see [OpExecMode](OpExecMode.md). The default value is **0**, indicating the `Default` mode. |

## Constraints

None

## Examples

```cpp
// Encapsulate the operator's execution mode.
OP_MODE(OP_EXEC_MODE_DEFAULT);
```
