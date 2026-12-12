# GetCacheLineSize

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:50:20.951Z pushedAt=2026-12-01T08:17:17.723Z nl=2 -->

## Function

Obtains the platform Cache Line size, in bytes.

## Prototype

```cpp
template <typename T>
uint32_t GetCacheLineSize([[maybe_unused]] const T *context)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| context | Input | Tiling context, which is of type `TilingContext` or `TilingParseContext`. |

## Return Values

uint32\_t: Returns the platform Cache Line size (currently 256 bytes).

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
compileInfo->cacheLineSize = GetCacheLineSize(context_);
```
