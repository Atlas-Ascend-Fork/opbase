# EZ3005 Not\_Supported\_Operator

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:58:01.433Z pushedAt=2026-12-01T08:17:17.899Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s indicate the operator name and operator type in order:

```text
No operator information library that supports operator %s (operator type: %s) can be found.
```

The following is an error example:

```text
No operator information library that supports operator Conv2D_1 (operator type: Conv2D) can be found.
```

## Possible Causes

The system does not have an operator information library supporting this operator.

## Solution

1. If a built-in operator is used, upgrade to a CANN operator package that supports this operator.
2. If a custom operator is used, develop and register this operator.
