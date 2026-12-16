# aicpu\_utils

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:24:02.388Z pushedAt=2026-12-01T08:17:17.123Z nl=2 -->

The APIs described in this section are reserved and may be changed or deprecated in the future. Therefore, you are not advised to pay attention to or use these APIs.

**Table 1** API list

| API Definition | Function |
| --- | --- |
| RecordAicpuTime(const size_t index) | When timestamp recording is enabled and `index` is valid, locks `gTimeStampMutex` through `std::lock_guard<std::mutex>`, calls the system function `clock_gettime` to obtain the `CLOCK_MONOTONIC` monotonic clock timestamp, and writes it to `gAicpuTimeStamp.tp[index]`. The lock is automatically released when the scope exits. The recording is skipped when recording is not enabled or the index is out of range. |

## Parameters and Return Values

| Parameter or Object | Type | Description and Constraints |
| --- | --- | --- |
| `index` | `const size_t` | Input parameter of `RecordAicpuTime`. Required and with no default value. Indicates the timestamp slot to write. The valid range is `0 <= index < kAicpuTimeStampNum`, and the current length is 10, i.e., 0 to 9. |
| `gTimeStampMutex` | `std::mutex` | Mutex object that protects the timestamp recording code section. |
| `gAicpuTimeStamp` | `AicpuTimeStamp` | Global timestamp structure instance, which contains the `timespec tp[kAicpuTimeStampNum]` array and the boolean switch `isEnable`. `tp[index]` is the corresponding slot, and `tv_sec` and `tv_nsec` indicate the seconds and nanoseconds fields respectively. |

`RecordAicpuTime` returns `void` and has no return value.
