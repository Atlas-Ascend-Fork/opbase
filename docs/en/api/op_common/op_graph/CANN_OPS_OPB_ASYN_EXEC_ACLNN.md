# CANN\_OPS\_OPB\_ASYN\_EXEC\_ACLNN

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:49:40.411Z pushedAt=2026-12-01T08:17:17.705Z nl=2 -->

## Function

The aclnn API is a general-purpose execution API (asynchronous API) for graph use cases. It internally calls the first-phase API and registers the second phase with the graph engine (GE) context.

## Prototype

```cpp
CANN_OPS_OPB_ASYN_EXEC_ACLNN(ctx, aclnnApi, ...)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| ctx | Input | Operator execution context (OpExecuteContext), which manages operator parameters and sets the Workspace size. |
| aclnnApi | Input | Name of the aclnn operator API to be called back, such as aclnnScatterList. |
| ... | Input | Operator input, output, and attribute parameters. Supports gert::Tensor, gert::Tensor list, scalar, attribute, and other types. |

## Return Values

Returns an int type. GRAPH_SUCCESS indicates that the Prepare phase succeeds, and GRAPH_FAILED indicates that the execution fails.

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
auto apiRet = CANN_OPS_OPB_ASYN_EXEC_ACLNN(hostApiCtx, aclnnScatterList, geTensorListVar, indices, update, mask,
                                           reduce, *axis);
OP_CHECK_IF(apiRet != GRAPH_SUCCESS, OP_LOGE(hostApiCtx->GetNodeName(), "apiRet failed:%d", apiRet),
            return GRAPH_FAILED);
```
