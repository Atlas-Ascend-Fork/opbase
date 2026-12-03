# EZ0013 Invalid\_Argument\_Tensor\_Shape\_Dim

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:55:26.173Z pushedAt=2026-12-01T08:17:17.831Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent, in order, the parameter name, the operator name or API name, the incorrect shape dims value, and the error cause:

```text
Parameters %s of %s have incorrect shape dims %s. Reason: %s.
```

The following is an error example:

```text
Parameters dy, cos and sin of RotaryPositionEmbeddingGrad have incorrect shape dims 3, 4 and 4. Reason: The numbers of dimensions of input dy, cos and sin should all be 3D or 4D.
```

## Solution

Check whether the shape dims values of the input or output tensor meet the requirements based on the error cause.
