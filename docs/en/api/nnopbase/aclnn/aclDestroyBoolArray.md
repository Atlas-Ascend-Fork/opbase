# aclDestroyBoolArray

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:18:06.781Z pushedAt=2026-12-01T08:17:17.018Z nl=2 -->

## Function

Destroys the aclBoolArray created by calling the [aclCreateBoolArray](aclCreateBoolArray.md) API.

## Prototype

```cpp
aclnnStatus aclDestroyBoolArray(const aclBoolArray *array)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| array | Input | aclBoolArray to be destroyed. |

## Return Values

0: success; others: failure. For the list of return codes, see [Common API Return Codes](public_interface_return_code.md).

## Constraints

None

## Examples

For details, see the [aclCreateBoolArray](aclCreateBoolArray.md) API call example.
