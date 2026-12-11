# InferShape4Reduce

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:43:49.959Z pushedAt=2026-12-01T08:17:17.548Z nl=2 -->

## Function

The InferShape method of Reduce operators in graph mode, used to infer the output tensor shape.

## Prototype

```cpp
ge::graphStatus InferShape4Reduce(gert::InferShapeContext *context)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| context | Input | `InferShape` context passed by GE. |

## Return Values

The return type is `ge::graphStatus`:

- ge::GRAPH\_SUCCESS: `InferShape` succeeded.
- ge::GRAPH\_FAILED: InferShape fails.

## Constraints

- The 0th input is the tensor to be reduced, and the 1st input is the reduction axis tensor. The axis data type is int32 or int64.
- The 0th attribute is keep_dims of the bool type.
- Applies only to Reduce operators that meet the above input and attribute layout. For shape-invariant element-wise operators such as IsFinite, use InferShape4Elewise.

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// When the inputs of ReduceSum are x and axes and the 0th attribute is keep_dims, the Reduce shape inference can be reused.
ge::graphStatus InferShape4ReduceSum(gert::InferShapeContext* context)
{
    return Ops::Base::InferShape4Reduce(context);
}
// Register the ReduceSum operator and its shape inference function with GE.
IMPL_OP_INFERSHAPE(ReduceSum).InferShape(InferShape4ReduceSum);
```
