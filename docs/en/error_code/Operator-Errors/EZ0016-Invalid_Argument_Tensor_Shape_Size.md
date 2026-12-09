# EZ0016 Invalid\_Argument\_Tensor\_Shape\_Size

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:55:39.611Z pushedAt=2026-12-01T08:17:17.838Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent, in order, the parameter name, the operator name or API name, the invalid shape size value, and the cause of the error:

```text
Parameters %s of %s have incorrect shape sizes %s. Reason: %s.
```

Error example 1:

```text
Parameters x and y of SwigluMxQuantWithDualAxis have incorrect shape sizes 1024 and 0. Reason: The shape size of x must be equal to the shape size of y.
```

Error example 2:

```text
Parameters query, key, cos and sin of operator ApplyRotaryPosEmb have incorrect shape sizes 0, 0, 0 and 0. Reason: All inputs must be non-empty tensors.
```

## Solution

Check whether the shape size of the input or output tensor meets the condition based on the error cause.
