# aclnnFinalize

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:20:57.320Z pushedAt=2026-12-01T08:17:17.070Z nl=2 -->

## Function

Deinitializes aclnnXxx in the single-operator API execution framework. Before a process exits, aclnn-related resources in the process must be released. Otherwise, an internal system error occurs, affecting services.

> **Note**:
> Either aclnnFinalize or aclFinalize can be called to deinitialize resources. The difference is that aclnnFinalize releases only aclnn-related resources, while aclFinalize releases various resources in the acl API, including aclnn. Therefore, aclnnFinalize is more lightweight than aclFinalize. If both APIs are called, no failure message is returned.

## Prototype

```cpp
aclnnStatus aclnnFinalize()
```

## Parameters

None

## Return Values

0: success; others: failure. For the list of return codes, see [Common API Return Codes](public_interface_return_code.md).

## Constraints

- This API must be used together with [aclnnInit](aclnnInit.md) to initialize and deinitialize aclnn resources.
- aclnnFinalize can be called only once in a process.

## Examples

For details, see the [aclnnInit](aclnnInit.md) API call example.
