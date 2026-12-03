# EZ0022 Invalid\_Argument

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:56:15.742Z pushedAt=2026-12-01T08:17:17.851Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent the parameter name, the operator name or API name, the incorrect tensor count, and the correct tensor count in order:

```text
Parameter %s of %s has invalid tensor num %ld. It should be %s.
```

The following is an error example:

```text
Parameter instance of Foreach has invalid tensor num 1000. It should be within the range [1, 950].
```

## Solution

Check whether the input or output tensor count meets the condition.
