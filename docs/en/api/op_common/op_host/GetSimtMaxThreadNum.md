# GetSimtMaxThreadNum

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:50:42.316Z pushedAt=2026-12-01T08:17:17.733Z nl=2 -->

## Function

Obtains the maximum SIMT thread count of the platform.

## Prototype

```cpp
template <typename T>
uint32_t GetSimtMaxThreadNum([[maybe_unused]] const T *context)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| context | Input | Tiling context, which is of type `TilingContext` or `TilingParseContext`. |

## Return Values

uint32\_t: Returns the maximum SIMT thread count of the platform (currently 2,048).

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
compileInfo->simtMaxThreadNum = GetSimtMaxThreadNum(context_);
```
