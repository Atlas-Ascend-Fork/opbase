# GetCurrentPlatformInfo

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:40:38.917Z pushedAt=2026-12-01T08:17:17.488Z nl=2 -->

## Function

Obtains NPU platform information, including the AI processor model and parameters.

## Prototype

```cpp
const PlatformInfo &GetCurrentPlatformInfo()
```

## Parameters

None

## Return Values

Returns a reference to PlatformInfo.

## Constraints

None

## Examples

```cpp
// Obtain the current platform information.
void func() {
    const PlatformInfo &npuInfo = GetCurrentPlatformInfo();
}
```
