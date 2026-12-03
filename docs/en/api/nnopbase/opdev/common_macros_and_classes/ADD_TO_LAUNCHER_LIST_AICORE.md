# ADD\_TO\_LAUNCHER\_LIST\_AICORE

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:24:33.840Z pushedAt=2026-12-01T08:17:17.134Z nl=2 -->

## Function

Creates an execution task of an AI Core operator and places the task in the aclOpExecutor execution queue. The task is executed when the second-phase API aclnn_Xxx_ is called.

## Prototype

```cpp
ADD_TO_LAUNCHER_LIST_AICORE(KERNEL_NAME, op_args...)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| KERNEL_NAME | Input | Operator name, for example, `Add`. |
| op_args... | Input | Operator parameters, including [OP_INPUT](OP_INPUT.md), [OP_OUTPUT](OP_OUTPUT.md), and [OP_ATTR](OP_ATTR.md). |

## Constraints

- If the operator requires `INFER_SHAPE`, this macro must be called after [INFER_SHAPE](INFER_SHAPE.md).
- The following are the APIs that will be called by the macro definition.

    ```text
    OP_INPUT(x...)
    OP_OUTPUT(x...)
    OP_ATTR(x...)
    OP_WORKSPACE(x...)
    OP_OUTSHAPE(x...)
    OP_OPTION(x...)
    OP_EMPTY_ARG
    OP_MODE(x...)
    ```

## Examples

```cpp
// Call ADD_TO_LAUNCHER_LIST_AICORE to create the execution task of the Add operator, where Add is the operator name, self and other are operator input parameters, and addOut is the operator output parameter.
ADD_TO_LAUNCHER_LIST_AICORE(Add, OP_INPUT(self, other), OP_OUTPUT(addOut));
```
