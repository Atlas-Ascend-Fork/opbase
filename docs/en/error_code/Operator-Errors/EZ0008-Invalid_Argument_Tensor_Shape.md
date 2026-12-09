# EZ0008 Invalid\_Argument\_Tensor\_Shape

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:54:49.810Z pushedAt=2026-12-01T08:17:17.816Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent the parameter name, operator name or API name, incorrect shape value, and correct shape value in order:

```text
Parameter %s of %s has incorrect shape [%s]. It should be [%s].
```

The following is an example of the error:

```text
Parameter y of Ger has incorrect shape [128]. It should be [32,64].
```

## Solution

Check whether the shape of the input or output tensor is correct.
