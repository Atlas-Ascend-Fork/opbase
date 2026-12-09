# aclDestroyScalarList

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:18:37.798Z pushedAt=2026-12-01T08:17:17.026Z nl=2 -->

## Function

Destroys the aclScalarList created by calling the [aclCreateScalarList](aclCreateScalarList.md) API.

## Prototype

```cpp
aclnnStatus aclDestroyScalarList(const aclScalarList *array)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| array | Input | aclScalarList to be destroyed. |

## Return Values

0: success; others: failure. For the list of return codes, see [Common API Return Codes](public_interface_return_code.md).

## Constraints

The aclScalar in the aclScalarList does not need to be destroyed again.

## Examples

For details, see the [aclCreateScalarList](aclCreateScalarList.md) API call example.
