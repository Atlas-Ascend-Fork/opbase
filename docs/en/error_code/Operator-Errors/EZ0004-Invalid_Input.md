# EZ0004 Invalid\_Input

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:54:29.832Z pushedAt=2026-12-01T08:17:17.807Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent the parameter name, operator name, or API name in order:

```text
Parameter %s of %s is required, but it is empty.
```

The following is an error example:

```text
Parameter input of Cumsum is required, but it is empty.
```

## Solution

Check whether the required parameters of the operator are set correctly.
