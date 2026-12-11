# GetUbSize

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:50:56.402Z pushedAt=2026-12-01T08:17:17.738Z nl=2 -->

## Function

Gets the size of the platform unified buffer (UB), in bytes.

## Prototype

```cpp
template <typename T>
uint32_t GetUbSize(const T *context)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| context | Input | Tiling context, which is of type `TilingContext` or `TilingParseContext`. |

## Return Values

Returns the platform UB size, of uint32\_t type. A return value of 0 indicates that the retrieval failed.

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
compileInfo->ubSize = GetUbSize(context_);
```
