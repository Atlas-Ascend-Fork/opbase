# EZ0014 Invalid\_Argument\_Tensor\_Shape\_Size

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:55:31.460Z pushedAt=2026-12-01T08:17:17.833Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent, in order, the parameter name, the operator name or API name, the incorrect shape size, and the correct shape size:

```text
Parameter %s of %s has incorrect shape size %s. It should be %s.
```

The error example is as follows:

```text
Parameter group_index of SwigluMxQuantWithDualAxis has incorrect shape size 0. It should be > 0.
```

## Solution

Check whether the shape size of the input or output tensor is correct.
