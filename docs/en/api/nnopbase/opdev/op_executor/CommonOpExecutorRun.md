# CommonOpExecutorRun

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:39:32.346Z pushedAt=2026-12-01T08:17:17.464Z nl=2 -->

## Function

Executes all tasks in the operator executor context based on `workspace` and `stream`.

## Prototype

```cpp
aclnnStatus CommonOpExecutorRun(void *workspace, uint64_t workspaceSize, aclOpExecutor *executor, aclrtStream stream)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| workspace | Input | Pointer to the workspace memory allocated on the device side based on the workspaceSize calculated by the L2 first-phase API. |
| workspaceSize | Input | Workspace size calculated by the L2 first-phase API. |
| executor | Input | Operator executor object generated after the L2 first-phase API is called. |
| stream | Input | A specified stream used to execute operator tasks within the executor. |

## Return Values

Success: ACLNN\_SUCCESS. Failure: aclnn error code.

## Constraints

- `executor` cannot be null.
- If `workspaceSize` is greater than 0, `workspace` cannot be null.

## Examples

```cpp
// Second-phase function of aclnnAdd. Execute the operators in the executor task queue.
aclnnStatus aclnnAdd(void *workspace, uint64_t workspaceSize, aclOpExecutor *executor, aclrtStream stream) {
    return CommonOpExecutorRun(workspace, workspaceSize, executor, stream);
}
```
