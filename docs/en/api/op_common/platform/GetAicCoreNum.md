# GetAicCoreNum

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:50:06.816Z pushedAt=2026-12-01T08:17:17.718Z nl=2 -->

## Function

Obtains the number of AI Core cores on the platform.

## Prototype

```cpp
template <typename T>
uint32_t GetAicCoreNum(const T *context)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| context | Input | Tiling context, which is of type `TilingContext` or `TilingParseContext`. |

## Return Values

Number of AI Core cores on the platform, of uint32\_t type. If **0** is returned, the number failed to be obtained.

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
compileInfo->vectorCoreNum = GetAicCoreNum(context_);
```
