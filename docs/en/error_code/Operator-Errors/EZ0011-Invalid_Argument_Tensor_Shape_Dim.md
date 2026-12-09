# EZ0011 Invalid\_Argument\_Tensor\_Shape\_Dim

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:55:13.005Z pushedAt=2026-12-01T08:17:17.827Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent, in order, the parameter name, the operator name or API name, the incorrect shape dim value, and the correct shape dim value:

```text
Parameter %s of %s has incorrect shape dim %s. It should be %s.
```

Error example 1:

```text
Parameter array of Bincount has incorrect shape dim 2D. It should be 1D.
```

Error example 2:

```text
Parameter x of SoftmaxV2 has incorrect shape dim 5D. It should be less than or equal to 4.
```

## Solution

Check whether the shape dim of the input or output tensor is correct.
