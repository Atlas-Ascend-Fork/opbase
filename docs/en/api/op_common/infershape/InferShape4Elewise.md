# InferShape4Elewise

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:43:35.914Z pushedAt=2026-12-01T08:17:17.543Z nl=2 -->

## Function

The InferShape method of Elewise operators in graph mode, used to infer the output tensor shape.

## Prototype

```cpp
ge::graphStatus InferShape4Elewise(gert::InferShapeContext *context)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| context | Output | `InferShape` context passed by GE. |

## Return Values

The return type is `ge::graphStatus`:

- ge::GRAPH\_SUCCESS: `InferShape` succeeded.
- ge::GRAPH\_FAIL: `InferShape` failed.

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Perform inferShape inference for the IsFinite operator. Its inference process is the same as that of the Elewise operator and can be reused directly.
ge::graphStatus InferShape4IsFinite(gert::InferShapeContext* context)
{
    return Ops::Base::InferShape4Elewise(context);
}
// Register the IsFinite operator and its inference function with GE.
IMPL_OP_INFERSHAPE(IsFinite).InferShape(InferShape4IsFinite);
}
```
