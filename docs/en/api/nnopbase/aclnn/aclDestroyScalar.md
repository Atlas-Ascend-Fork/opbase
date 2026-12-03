# aclDestroyScalar

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:18:31.884Z pushedAt=2026-12-01T08:17:17.023Z nl=2 -->

## Function

Destroys the aclScalar created by calling the [aclCreateScalar](aclCreateScalar.md) API.

## Prototype

```cpp
aclnnStatus aclDestroyScalar(const aclScalar *scalar)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| scalar | Input | Pointer to the scalar to be destroyed. |

## Return Values

0: success; others: failure. For the list of return codes, see [Common API Return Codes](public_interface_return_code.md).

## Constraints

None

## Examples

For details, see the [aclCreateScalar](aclCreateScalar.md) API call example.
