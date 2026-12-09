# GetSocVersion

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:40:54.129Z pushedAt=2026-12-01T08:17:17.495Z nl=2 -->

## Function

Obtains the short version of the AI processor model, in the format of Ascend_*xxx*_.

## Prototype

```cpp
SocVersion GetSocVersion()
```

## Parameters

None

## Return Values

`SoCversion`

## Constraints

None

## Examples

```cpp
void func() {
    // Replace ASCENDXXX with the actual version model.
    if (GetCurrentPlatformInfo().GetSocVersion() != SocVersion::ASCENDXXX) {
        return;
    }
}
```
