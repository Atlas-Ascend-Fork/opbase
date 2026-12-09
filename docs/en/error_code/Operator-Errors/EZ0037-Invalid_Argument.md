# EZ0037 Invalid\_Argument

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:57:36.103Z pushedAt=2026-12-01T08:17:17.886Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent the parameter name, operator name or API name, and error cause in order:

```text
Parameter %s of %s is invalid. Reason: %s.
```

The following is an error example:

```text
Parameter blockTable of IncreFlashAttention is invalid. Reason: blockTable must be empty when D of query and key is not equal to D of value.
```

## Solution

Check whether the input/output tensor meets the requirements.
