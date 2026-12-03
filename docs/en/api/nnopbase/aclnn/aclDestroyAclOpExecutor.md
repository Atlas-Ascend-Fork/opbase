# aclDestroyAclOpExecutor

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:18:08.174Z pushedAt=2026-12-01T08:17:17.015Z nl=2 -->

## Function

aclOpExecutor is an operator executor defined by the framework. It is a container for executing operator computation. You can use it without learning about its internal implementation.

- For an aclOpExecutor in the non-reuse state, the framework automatically creates an aclOpExecutor when the first-phase API aclxxXxxGetWorkspaceSize is called, and automatically destroys the aclOpExecutor when the second-phase API aclxxXxx is called. There is no need to manually call this API to destroy it.
- For an aclOpExecutor in the reuse state ([aclSetAclOpExecutorRepeatable](aclSetAclOpExecutorRepeatable.md) is called to enable reuse), the operator executor is managed by the user. Therefore, this API must be explicitly called to destroy the aclOpExecutor.

## Prototype

```cpp
aclnnStatus aclDestroyAclOpExecutor(aclOpExecutor *executor)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| executor | Input | aclOpExecutor to be destroyed. |

## Return Values

0: success; others: failure. For the list of return codes, see [Common API Return Codes](public_interface_return_code.md).

Possible causes:

- If error code 561103 is returned, `executor` is a null pointer.

## Constraints

This API must be used together with [aclSetAclOpExecutorRepeatable](aclSetAclOpExecutorRepeatable.md). They are used to reuse and destroy the aclOpExecutor, respectively.

## Examples

For details, see the [aclSetAclOpExecutorRepeatable](aclSetAclOpExecutorRepeatable.md) API call example.
