# InferShape4Broadcast

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:43:30.230Z pushedAt=2026-12-01T08:17:17.541Z nl=2 -->

## Function

The InferShape method of broadcast operators in graph mode, used to infer the output tensor shape. The overload without inputNum always uses the first two inputs. The other overload uses inputNum to specify the number of inputs.

## Prototype

```cpp
ge::graphStatus InferShape4Broadcast(gert::InferShapeContext* context)
```

```cpp
ge::graphStatus InferShape4Broadcast(gert::InferShapeContext* context, size_t inputNum)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| context | Input | `InferShape` context passed by GE. |
| inputNum | Input | Number of inputs participating in broadcast. The value must be greater than or equal to 1. |

## Return Values

The return type is `ge::graphStatus`:

- ge::GRAPH\_SUCCESS: `InferShape` succeeded.
- ge::GRAPH_FAILED: `InferShape` failed.

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Dual-input use case: The Add operator infers the output shape based on broadcasting rules.
ge::graphStatus InferShape4Add(gert::InferShapeContext* context)
{
    return Ops::Base::InferShape4Broadcast(context);
}
IMPL_OP_INFERSHAPE(Add).InferShape(InferShape4Add);

// Multi-input use case: a multi-input broadcast operator.
ge::graphStatus InferShape4MyOp(gert::InferShapeContext* context)
{
    return Ops::Base::InferShape4Broadcast(context, 3); // 3 inputs
}
IMPL_OP_INFERSHAPE(MyOp).InferShape(InferShape4MyOp);
```
