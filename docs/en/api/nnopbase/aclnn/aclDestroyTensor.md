# aclDestroyTensor

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:18:56.177Z pushedAt=2026-12-01T08:17:17.031Z nl=2 -->

## Function

Destroys the aclTensor created by calling the [aclCreateTensor](aclCreateTensor.md) API.

## Prototype

```cpp
aclnnStatus aclDestroyTensor(const aclTensor *tensor)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| tensor | Input | Pointer to the tensor to be destroyed. |

## Return Values

0: success; others: failure. For the list of return codes, see [Common API Return Codes](public_interface_return_code.md).

## Constraints

None

## Examples

For details, see the [aclCreateTensor](aclCreateTensor.md) API call example.
