# EZ0009 Invalid\_Argument\_Tensor\_Shape

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:54:58.195Z pushedAt=2026-12-01T08:17:17.821Z nl=2 -->

## Error Message

Below is the error message format. The placeholders %s represent, in order, the parameter name, the operator name or API name, the invalid shape value, and the error cause:

```text
Parameter %s of %s has incorrect shape [%s]. Reason: %s.
```

The following is an error example:

```text
Parameter indices 0th tensor of DynamicStitch has incorrect shape [2,-1,128]. Reason: The input indices's tensor has negative dimension.
```

## Solution

Check whether the shape of the input or output tensor is correct based on the error cause.
