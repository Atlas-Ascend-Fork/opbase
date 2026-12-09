# EZ0012 Invalid\_Argument\_Tensor\_Shape\_Dim

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:55:17.780Z pushedAt=2026-12-01T08:17:17.829Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent, in order, the parameter name, the operator name or API name, the invalid shape dim value, and the error cause:

```text
Parameter %s of %s has incorrect shape dim %s. Reason: %s.
```

The following is an error example:

```text
Parameter query of ApplyRotaryPosEmb has incorrect shape dim 3D. Reason: The shape dims of input query must be 4 when the attr layout is 1 (BSND).
```

## Solution

Check whether the shape dim of the input or output tensor is correct based on the error cause.
