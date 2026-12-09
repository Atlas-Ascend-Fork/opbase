# EZ0015 Invalid\_Argument\_Tensor\_Shape\_Size

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:55:33.971Z pushedAt=2026-12-01T08:17:17.836Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s indicate the parameter name, the operator name or API name, the incorrect shape size value, and the error cause in order:

```text
Parameter %s of %s has incorrect shape size %s. Reason: %s.
```

The following is an error example:

```text
Parameter y of ResizeLinear has incorrect shape size [144,144,1]. Reason: The linear-dimension of output y must be equal to value (256) of input parameter size.
```

## Solution

Check whether the shape size of the input or output tensor meets the condition based on the error cause.
