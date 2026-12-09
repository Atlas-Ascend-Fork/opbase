# GetSectorCacheLineSize

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:50:31.058Z pushedAt=2026-12-01T08:17:17.728Z nl=2 -->

## Function

Obtains the size of the platform Sector Cache Line, in bytes. The value is half of the Cache Line size.

## Prototype

```cpp
template <typename T>
uint32_t GetSectorCacheLineSize([[maybe_unused]] const T *context)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| context | Input | Tiling context, which is of type `TilingContext` or `TilingParseContext`. |

## Return Values

uint32\_t: Returns the platform Sector Cache Line size (currently 128 bytes).

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
compileInfo->sectorCacheLineSize = GetSectorCacheLineSize(context_);
```
