# L2\_DFX\_PHASE\_1

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:25:50.476Z pushedAt=2026-12-01T08:17:17.159Z nl=2 -->

## Function

Collects latency statistics on and prints input parameters of the L2 first-phase API `aclnnXxxGetWorkspaceSize`. It must be called at the beginning of the first-phase API.

## Prototype

```cpp
L2_DFX_PHASE_1(APIName, IN, OUT)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| APIName | Input | Name of the L2 API on the host side, for example, aclnn*Xxx*. |
| IN | Input | Input parameters of an operator. It is encapsulated by [DFX_IN](DFX_IN.md). |
| OUT | Input | Output parameters of an operator. It is encapsulated by [DFX_OUT](DFX_OUT.md). |

## Constraints

- This macro must be called at the beginning of the L2 first-phase API. Otherwise, the latency statistics may be inaccurate. The input parameters must be strictly consistent with those of the L2 API.
- The following macros are used to construct the IN and OUT arguments of the macro above.

    ```cpp
    #define DFX_IN(...) std::make_tuple(__VA_ARGS__)
    #define DFX_OUT(...) std::make_tuple(__VA_ARGS__)
    ```

## Examples

```cpp
// Collects latency statistics on and prints parameters of the L2 first-phase API of the abs operator. self is the input of the abs operator, and out is the output of the abs operator.
L2_DFX_PHASE_1(aclnnAbs, DFX_IN(self), DFX_OUT(out));
```
