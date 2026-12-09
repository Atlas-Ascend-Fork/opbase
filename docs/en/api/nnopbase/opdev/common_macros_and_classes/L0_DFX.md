# L0\_DFX

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:25:33.039Z pushedAt=2026-12-01T08:17:17.156Z nl=2 -->

## Function

Collects the latency statistics of the L0 API (Profiling) and prints input parameters.

## Prototype

```cpp
L0_DFX(profilingName, ...)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| profilingName | Input | Name of the L0 API on the host, for example, `AddAICore`. |
| ... | Input | Input parameter of the L0 API on the host. It is a variable-length parameter. |

## Constraints

1. The L0_DFX macro must be placed in the first line of the L0 API to ensure the accuracy of latency statistics. Incorrect placement may cause statistical deviation or undefined errors.
2. When using this macro in the L0 function, do not enclose the macro using curly brackets. Otherwise, inaccurate latency statistics or undefined errors may occur.
3. Do not call the L0 API that uses the L0_DFX macro recursively or nest it within the function. This prevents conflicts in latency statistics logic.

## Examples

```cpp
// Obtain the latency statistics and parameter printing of the L0 API AddAiCore. AddAiCore is the name of the L0 API, and self, other, and addOut are the parameters of the L0 API.
L0_DFX(AddAiCore, self, other, addOut);
```
