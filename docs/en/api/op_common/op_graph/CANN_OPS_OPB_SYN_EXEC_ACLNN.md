# CANN\_OPS\_OPB\_SYN\_EXEC\_ACLNN

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:49:41.589Z pushedAt=2026-12-01T08:17:17.708Z nl=2 -->

## Function

The aclnn API is a general execution API (synchronous API) for graph use cases. It serially calls the two-phase execution internally.

## Prototype

```cpp
CANN_OPS_OPB_SYN_EXEC_ACLNN(ctx, aclnnApi, ...)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| ctx | Input | Operator execution context (OpExecuteContext), used to allocate Workspace and obtain Stream. |
| aclnnApi | Input | Name of the aclnn operator API to be called back, such as aclnnScatterList. |
| ... | Input | Operator input, output, and attribute parameters. Supports gert::Tensor, gert::Tensor list, scalar, attribute, and other types. |

## Return Values

Returns an int type. GRAPH_SUCCESS indicates successful execution, and GRAPH_FAILED indicates failed execution.

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
auto apiRet = CANN_OPS_OPB_SYN_EXEC_ACLNN(hostApiCtx, aclnnScatterList, geTensorListVar, indices, update, mask,
                                          reduce, *axis);
OP_CHECK_IF(apiRet != GRAPH_SUCCESS, OP_LOGE(hostApiCtx->GetNodeName(), "apiRet failed:%d", apiRet),
            return GRAPH_FAILED);
```
