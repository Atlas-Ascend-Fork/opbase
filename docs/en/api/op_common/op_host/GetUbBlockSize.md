# GetUbBlockSize

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:50:54.072Z pushedAt=2026-12-01T08:17:17.736Z nl=2 -->

## Function

Obtains the block size of the platform unified buffer (UB), in bytes.

## Prototype

```cpp
template <typename T>
uint32_t GetUbBlockSize([[maybe_unused]] const T *context)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| context | Input | Tiling context, which is of type `TilingContext` or `TilingParseContext`. |

## Return Values

uint32\_t: Returns the block size of the platform UB (currently 32 bytes).

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
compileInfo->ubBlockSize = GetUbBlockSize(context_);
```
