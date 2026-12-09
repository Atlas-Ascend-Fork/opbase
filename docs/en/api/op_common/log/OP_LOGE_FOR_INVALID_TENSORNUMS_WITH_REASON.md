# OP\_LOGE\_FOR\_INVALID\_TENSORNUMS\_WITH\_REASON

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:47:33.657Z pushedAt=2026-12-01T08:17:17.646Z nl=2 -->

## Function

Records and reports an error of invalid number of tensors for multiple parameters (with a reason). When the number of tensors of multiple operator parameters is incorrect, an ERROR-level log (including the specific reason) is output and the EZ0023 error code is reported.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_TENSORNUMS_WITH_REASON(entityName, paramNames, incorrectNums, reason)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| entityName | Input | Operator name or aclnn API name. Supported types: const char* and std::string. |
| paramNames | Input | List of parameter names. Supported types: const char* and std::string. |
| incorrectNums | Input | List of actual numbers of tensors. Supported types: const char* and std::string. Multiple quantities are concatenated into a single string, in one-to-one correspondence with paramNames. |
| reason | Input | Error reason. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Expected output (take sp=2, lseCount=5, goCount=4 as an example): Parameters lse and go of AttentionUpdate have invalid tensor nums 5 and 4.
//          Reason: The number of tensors in input lse and go should be twice the attr sp, where sp is 2.
if (lseCount != sp * 2 || goCount != sp * 2) {
    std::string numMsg = std::to_string(lseCount) + " and " + std::to_string(goCount);
    OP_LOGE_FOR_INVALID_TENSORNUMS_WITH_REASON("AttentionUpdate", "lse and go",
        numMsg.c_str(),
        "The number of tensors in input lse and go should be twice the attr sp, where sp is 2.");
    return ge::GRAPH_FAILED;
}
```
