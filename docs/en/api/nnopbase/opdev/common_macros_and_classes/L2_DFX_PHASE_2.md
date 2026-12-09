# L2\_DFX\_PHASE\_2

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:25:52.959Z pushedAt=2026-12-01T08:17:17.162Z nl=2 -->

## Function

Collects latency statistics on the L2 second-phase API aclnn\_Xxx\_. It must be called at the beginning of the second-phase API.

## Prototype

```cpp
L2_DFX_PHASE_2(APIName)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| APIName | Input | Name of the L2 API on the host side, for example, aclnn*Xxx*. |

## Constraints

This macro must be called at the beginning of the L2 second-phase API. Otherwise, the latency statistics may be inaccurate.

## Examples

```cpp
// Latency statistics for the L2 second-phase API of the abs operator.
L2_DFX_PHASE_2(aclnnAbs);
```
