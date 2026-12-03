# EZ3004 Not\_Supported\_Operator

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:57:59.895Z pushedAt=2026-12-01T08:17:17.897Z nl=2 -->

## Error Message

Below is the error message format. The placeholders %s represent the operator information library name, operator name, operator type, and error cause in order:

```text
The operator information library %s does not support the operator %s (operator type: %s). Cause: %s.
```

The following is an error example:

```text
The operator information library AIcoreEngine does not support the operator Conv2D_1 (operator type: Conv2D). Cause: data type DT_FLOAT of input x is not supported.
```

## Solution

1. If a built-in operator is used, upgrade to a CANN operator package that supports the required specification.
2. If a custom operator is used, register and use a custom operator that meets the required specification.
