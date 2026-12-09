# aicpu\_utils

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:24:02.388Z pushedAt=2026-12-01T08:17:17.123Z nl=2 -->

The APIs described in this section are reserved and may be changed or deprecated in the future. Therefore, you are not advised to pay attention to or use these APIs.

**Table 1** API list

| API Definition | Function |
| --- | --- |
| RecordAicpuTime(const size_t index) | Records the current timestamp when executing an operator task. |
| lk(gTimeStampMutex) | Mutex of the timestamp structure. |
| clock_gettime(CLOCK_MONOTONIC, &(gAicpuTimeStamp.tp[index])) | Calls the system function to obtain the current system timestamp. |
