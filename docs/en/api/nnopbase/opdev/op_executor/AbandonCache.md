# AbandonCache

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:38:14.297Z pushedAt=2026-12-01T08:17:17.441Z nl=2 -->

## Function

This function is a member function of the aclOpExecutor class. It disables the aclnn cache functionality.

This functionality means that after an aclnn operator is called for the first time, the framework records the operator cache. On subsequent calls, the execution of the first-phase aclnnXxxGetWorkspaceSize function is skipped to optimize performance.

## Prototype

```cpp
void AbandonCache(bool disableRepeat = false)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| disableRepeat | Input | Whether to disable aclOpExecutor reuse. `true` marks the executor as non-reusable. The default value `false` keeps the current reuse mode unchanged. Both values invalidate the existing operator cache. |

## Return Values

None

## Constraints

If the `aclnnXxxGetWorkspaceSize` function must be executed in the first phase, `AbandonCache` needs to be explicitly called in this function.

## Examples

```cpp
void aclnnAddGetWorkspaceSize(..., uint64_t *workspaceSize, aclOpExecutor **executor) {
    auto uniqueExecutor = CREATE_EXECUTOR();
    ......
    uniqueExecutor.get()->AbandonCache();
}
```
