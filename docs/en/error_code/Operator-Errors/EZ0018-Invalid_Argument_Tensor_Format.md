# EZ0018 Invalid\_Argument\_Tensor\_Format

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:55:52.366Z pushedAt=2026-12-01T08:17:17.843Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent the parameter name, operator name or API name, incorrect format value, and error cause in order:

```text
Parameters %s of %s have incorrect formats %s. Reason: %s.
```

The following is an error example:

```text
Parameters x and y of OperatorName have incorrect formats ND and NCHW. Reason: The formats of all inputs must match.
```

## Solution

Check whether the format of the input or output tensor meets the condition based on the error cause.
