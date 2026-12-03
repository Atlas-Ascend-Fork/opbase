# OpExecMode

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:27:01.020Z pushedAt=2026-12-01T08:17:17.195Z nl=2 -->

The OpExecMode enum class represents the execution mode of an operator. Its definition is as follows:

```cpp
enum class OpExecMode : uint32_t {
    // ExecMode support OR operation
    OP_EXEC_MODE_DEFAULT = 0,
    OP_EXEC_MODE_HF32T = 1,
    OP_EXEC_MODE_RESERVED = 0xFFFFFFFF
};
```
