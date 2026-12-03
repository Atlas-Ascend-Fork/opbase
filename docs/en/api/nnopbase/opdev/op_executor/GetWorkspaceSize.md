# GetWorkspaceSize

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:39:48.541Z pushedAt=2026-12-01T08:17:17.467Z nl=2 -->

## Function

This function is a member function of the aclOpExecutor class.

Computes the required workspace size based on the L0 API called in the L2 first phase.

## Prototype

```cpp
uint64_t GetWorkspaceSize()
```

## Parameters

None

## Return Values

Returns the workspace size required by the L2 first-phase API during execution.

## Constraints

None

## Examples

```cpp
// aclnn boilerplate
void aclnnAddGetWorkspaceSize(..., uint64_t *workspaceSize, aclOpExecutor **executor) {
    auto uniqueExecutor = CREATE_EXECUTOR();
    ......
    *workspaceSize = uniqueExecutor->GetWorkspaceSize();
}
```
