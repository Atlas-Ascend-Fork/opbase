# aclDestroyIntArray

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:18:39.378Z pushedAt=2026-12-01T08:17:17.029Z nl=2 -->

## Function

Destroys the aclIntArray created by calling the [aclCreateIntArray](aclCreateIntArray.md) API.

## Prototype

```cpp
aclnnStatus aclDestroyIntArray(const aclIntArray *array)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| array | Input | aclIntArray to be destroyed. |

## Return Values

0: success; others: failure. For the return code list, see [Common API Return Codes](public_interface_return_code.md).

## Constraints

None

## Examples

For details, see the [aclCreateIntArray](aclCreateIntArray.md) API call example.
