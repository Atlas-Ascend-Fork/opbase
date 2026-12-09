# aclDestroyTensorList

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:18:57.371Z pushedAt=2026-12-01T08:17:17.034Z nl=2 -->

## Function

Destroys the aclTensorList created by calling the [aclCreateTensorList](aclCreateTensorList.md) API.

## Prototype

```cpp
aclnnStatus aclDestroyTensorList(const aclTensorList *array)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| array | Input | aclTensorList to be destroyed. |

## Return Values

0: success; others: failure. For the return code list, see [Common API Return Codes](public_interface_return_code.md).

## Constraints

The aclTensor in the aclTensorList does not need to be destroyed again.

## Examples

For details, see the [aclCreateTensorList](aclCreateTensorList.md) API call example.
