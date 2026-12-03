# Reserved APIs

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:23:05.037Z pushedAt=2026-12-01T08:17:17.107Z nl=2 -->

This section lists the reserved common APIs, which may be changed or deprecated in later versions. Therefore, you are advised not to pay attention to or use these APIs.

**Table 1** Reserved APIs

| API | Description |
| --- | --- |
| `AclSetInputTensorAddr(aclOpExecutor* executor, const size_t index, aclTensor *tensor, void *addr)` | Has the same function as [aclSetInputTensorAddr](aclSetInputTensorAddr.md). |
| `AclSetOutputTensorAddr(aclOpExecutor* executor, const size_t index, aclTensor *tensor, void *addr)` | Has the same function as [aclSetOutputTensorAddr](aclSetOutputTensorAddr.md). |
| `AclSetDynamicInputTensorAddr(aclOpExecutor* executor, size_t irIndex, const size_t relativeIndex, aclTensorList *tensors, void *addr)` | Has the same function as [aclSetDynamicInputTensorAddr](aclSetDynamicInputTensorAddr.md). |
| `AclSetDynamicOutputTensorAddr(aclOpExecutor* executor, size_t irIndex, const size_t relativeIndex, aclTensorList *tensors, void *addr)` | Has the same function as [aclSetDynamicOutputTensorAddr](aclSetDynamicOutputTensorAddr.md). |
| `AclSetTensorAddr(aclOpExecutor* executor, const size_t index, aclTensor *tensor, void *addr)` | Has the same function as [aclSetTensorAddr](aclSetTensorAddr.md). |
| `AclSetDynamicTensorAddr(aclOpExecutor* executor, size_t irIndex, const size_t relativeIndex, aclTensorList *tensors, void *addr)` | Has the same function as [aclSetDynamicTensorAddr](aclSetDynamicTensorAddr.md). |
