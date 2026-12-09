# GetSocLongVersion

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:40:42.544Z pushedAt=2026-12-01T08:17:17.490Z nl=2 -->

## Function

Obtains the long model information of the AI processor, in the format of "Ascendxxxyy".

## Prototype

```cpp
const std::string &GetSocLongVersion()
```

## Parameters

None

## Return Values

Long version of the model in string format.

## Constraints

None

## Examples

```cpp
void func() {
    // Replace Ascendxxx with the actual model.
    if (GetCurrentPlatformInfo().GetSocLongVersion() != "Ascendxxxyy") {
        return;
    }
}
```
