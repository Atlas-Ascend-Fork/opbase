# ReleaseTo

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:40:12.690Z pushedAt=2026-12-01T08:17:17.475Z nl=2 -->

## Function

Passes the `aclOpExecutor` pointer stored in `UniqueExecutor` to the `executor` produced at the first phase of an L2 API.

## Prototype

```cpp
void ReleaseTo(aclOpExecutor **executor)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| executor | Output | Output parameter. It assigns the `aclOpExecutor` pointer from `UniqueExecutor` to `executor`. |

## Return Values

None

## Constraints

`executor` cannot be null.

## Examples

```cpp
// aclnn boilerplate.
void aclnnAddGetWorkspaceSize(..., uint64_t *workspaceSize, aclOpExecutor **executor) {
    auto uniqueExecutor = CREATE_EXECUTOR();
    ......
    uniqueExecutor.ReleaseTo(executor);
}
```
