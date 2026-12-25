# OP\_EMPTY\_ARG

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:26:12.803Z pushedAt=2026-12-01T08:17:17.170Z nl=2 -->

## Function

Specifies an empty parameter.

## Prototype

```cpp
OP_EMPTY_ARG
```

## Parameters

None

## Constraints

None

## Examples

```cpp
// Serves as a placeholder for the attribute parameter of INFER_SHAPE, indicating that the operator has no attribute
auto ret = INFER_SHAPE(ArgMaxV2, OP_INPUT(x, dimTensor), OP_OUTPUT(out), OP_EMPTY_ARG);
```
