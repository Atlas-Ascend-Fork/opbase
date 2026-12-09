# GetSimtMaxDCacheSize

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:50:33.708Z pushedAt=2026-12-01T08:17:17.730Z nl=2 -->

## Function

Obtains the maximum SIMT DCache size of the platform, in bytes.

## Prototype

```cpp
template <typename T>
uint32_t GetSimtMaxDCacheSize([[maybe_unused]] const T *context)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| context | Input | Tiling context, which is of type `TilingContext` or `TilingParseContext`. |

## Return Values

uint32\_t: Returns the maximum SIMT DCache size of the platform (currently 128 \* 1024 bytes = 131,072 bytes).

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
compileInfo->simtMaxDCacheSize = GetSimtMaxDCacheSize(context_);
```
