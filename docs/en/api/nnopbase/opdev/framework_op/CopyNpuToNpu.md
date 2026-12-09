# CopyNpuToNpu

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:34:14.879Z pushedAt=2026-12-01T08:17:17.348Z nl=2 -->

## Function

Creates a device-to-device data copy task and enqueues it into the executor's task queue.

## Prototype

```cpp
aclnnStatus CopyNpuToNpu(const aclTensor *src, const aclTensor *dst, aclOpExecutor *executor)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| src | Input | Source tensor to copy. |
| dst | Input | Destination tensor. |
| executor | Input | An operator executor declared in the first phase of an L2 API. |

## Return Values

`ACLNN_SUCCESS` (status code **0**) is returned if the copy task is successfully created. Otherwise, another `aclnn` error code is returned.

## Constraints

The input pointer cannot be null.

## Examples

```cpp
// Create a copy task from src to dst. Return if it fails.
void Func(const aclTensor *src, const aclTensor *dst, aclOpExecutor *executor) {
    if (CopyNpuToNpu(src, dst, executor) != ACLNN_SUCCESS) {
        return;
    }
}
```
