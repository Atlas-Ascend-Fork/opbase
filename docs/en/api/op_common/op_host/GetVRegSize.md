# GetVRegSize

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:50:57.200Z pushedAt=2026-12-01T08:17:17.740Z nl=2 -->

## Function

Obtains the size of the platform vector register, in bytes.

## Prototype

```cpp
template <typename T>
uint32_t GetVRegSize(const T *context)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| context | Input | Tiling context, which is of type `TilingContext` or `TilingParseContext`. |

## Return Values

uint32\_t: Returns the vector register size of the current platform, in bytes.

- DAV\_5162 architecture returns 32 bytes, and other architectures return 256 bytes.
- Returns 0 when context is null or the platform information cannot be obtained (GetPlatformInfo() returns a null pointer).

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
compileInfo->vRegSize = GetVRegSize(context_);
```
