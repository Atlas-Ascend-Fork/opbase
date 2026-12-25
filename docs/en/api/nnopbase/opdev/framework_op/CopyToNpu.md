# CopyToNpu

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:34:15.641Z pushedAt=2026-12-01T08:17:17.351Z nl=2 -->

## Function

Creates a host-to-device data copy task and enqueues it into the executor's task queue.

## Prototype

```cpp
const aclTensor *CopyToNpu(const aclTensor *src, aclOpExecutor *executor)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| src | Input | Host-side data to be copied to the device side. |
| executor | Input | An operator executor declared in the first phase of an L2 API. |

## Return Values

If the task creation succeeds, an `aclTensor` is returned, pointing to the device-side data after the copy. If the task creation fails, `nullptr` is returned.

## Constraints

The input pointer cannot be null.

## Examples

```cpp
// Initialize a host-side tensor and copy it to dst, where dst is a device-side tensor.
void Func(aclOpExecutor *executor) {
    constexpr uint64_t arrayLen = 10;
    int64_t myArray[arrayLen] = {};
    auto src = executor->ConvertToTensor(myArray, arrayLen, op::DataType::DT_INT64);
    auto dst = CopyToNpu(src, executor);
}
```
