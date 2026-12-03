# ADD\_TO\_LAUNCHER\_LIST\_AICPU

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:24:40.673Z pushedAt=2026-12-01T08:17:17.140Z nl=2 -->

## Function

Creates an execution task of an AI CPU operator and places the task in the aclOpExecutor execution queue. The task is executed when the second-phase API aclnn_Xxx_ is called.

## Prototype

```cpp
ADD_TO_LAUNCHER_LIST_AICPU(KERNEL_NAME, attrNames, opArgs...)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| KERNEL_NAME | Input | Operator name, for example, `Add`. |
| attrNames | Input | Operator attribute name. For details, see [OP_ATTR_NAMES](OP_ATTR_NAMES.md). |
| opArgs... | Input | Operator parameters. |

## Constraints

- If the operator requires `INFER_SHAPE`, this macro must be called after [INFER_SHAPE](INFER_SHAPE.md).
- The following are the APIs that will be called by the macro definition.

    ```text
    OP_ATTR_NAMES
    OP_INPUT(x...)
    OP_OUTPUT(x...)
    OP_ATTR(x...)
    ```

## Examples

```cpp
// Call ADD_TO_LAUNCHER_LIST_AICPU to create the operator execution task for the IndexPut operator, where IndexPut is the operator name, accumulate is the operator attribute name, selfRef, values, masks, and indices are operator input parameters, and out is the operator output parameter.
ADD_TO_LAUNCHER_LIST_AICPU(IndexPut, OP_ATTR_NAMES({"accumulate"}), OP_INPUT(selfRef, values, masks, indices), OP_OUTPUT(out), OP_ATTR(accumulate));
```
