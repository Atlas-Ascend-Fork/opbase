# aclDestroyFloatArray

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:18:14.739Z pushedAt=2026-12-01T08:17:17.020Z nl=2 -->

## Function

Destroys the aclFloatArray created by calling the [aclCreateFloatArray](aclCreateFloatArray.md) API.

## Prototype

```cpp
aclnnStatus aclDestroyFloatArray(const aclFloatArray *array)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| array | Input | aclFloatArray to be destroyed. |

## Return Values

0: success; others: failure. For the list of return codes, see [Common API Return Codes](public_interface_return_code.md).

## Constraints

None

## Examples

For details, see the [aclCreateFloatArray](aclCreateFloatArray.md) API call example.
