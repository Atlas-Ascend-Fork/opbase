# GetAivCoreNum

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:50:10.485Z pushedAt=2026-12-01T08:17:17.720Z nl=2 -->

## Function

Obtains the number of AI Vector cores.

## Prototype

```cpp
template <typename T>
uint32_t GetAivCoreNum(const T *context)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| context | Input | Tiling context, which is of type `TilingContext` or `TilingParseContext`. |

## Return Values

Number of AI Vector cores, as a `uint32_t`. If **0** is returned, the number failed to be obtained.

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
compileInfo->vectorCoreNum = GetAivCoreNum(context_);
```
