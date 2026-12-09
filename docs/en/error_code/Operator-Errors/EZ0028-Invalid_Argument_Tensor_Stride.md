# EZ0028 Invalid\_Argument\_Tensor\_Stride

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:56:46.591Z pushedAt=2026-12-01T08:17:17.866Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent the input parameter name, the operator name or API name, the incorrect stride value, and the correct stride value, in that order:

```text
Parameter %s of %s has incorrect stride %s, it should be %s.
```

The following is an error example:

```text
Parameter x of Conv2dv2 has incorrect stride [1, 2, 3, 4], it should be [1, 1, 1, 1].
```

## Solution

Check whether the stride of the input/output tensor is correct.
