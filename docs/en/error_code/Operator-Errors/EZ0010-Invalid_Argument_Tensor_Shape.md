# EZ0010 Invalid\_Argument\_Tensor\_Shape

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:55:10.821Z pushedAt=2026-12-01T08:17:17.824Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent, in order, the parameter name, the operator name or API name, the invalid shape value, and the error cause:

```text
Parameters %s of %s have incorrect shapes %s. Reason: %s.
```

The following is an error example:

```text
Parameters indices 0th tensor and x 0th tensor of DynamicStitch have incorrect shapes [2,3] and [4,5,6]. Reason: The shape of indices's tensor should match the shape formed by the first 2 axes of x's corresponding tensor.
```

## Solution

Check whether the shape of the input or output tensor meets the requirements based on the error cause.
