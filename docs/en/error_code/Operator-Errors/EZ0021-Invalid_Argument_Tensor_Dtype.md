# EZ0021 Invalid\_Argument\_Tensor\_Dtype

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:56:05.201Z pushedAt=2026-12-01T08:17:17.849Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent the parameter name, operator name or API name, invalid data type value, and error cause in order:

```text
Parameters %s of %s have incorrect dtypes %s. Reason: %s.
```

The following is an error example:

```text
Parameters cos and dy of RotaryPositionEmbeddingGrad have incorrect dtypes FLOAT16 and FLOAT32. Reason: The dtypes of input cos and input dy should be the same.
```

## Solution

Check whether the data type of the input or output tensor meets the requirements based on the error cause.
