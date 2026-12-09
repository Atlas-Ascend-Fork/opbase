# EZ1009 Execution\_Error

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:53:19.363Z pushedAt=2026-12-01T08:17:17.781Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s indicate the operator name and the error cause in order:

```text
Failed to execute operator %s. Reason: %s.
```

The following is an error example:

```text
Failed to execute operator AddCustom. Reason: The dtype or format of the actual input or output parameter of the operator is inconsistent with that defined in the operator prototype OpDef.
```

## Solution

Locate the problem based on the hint in Reason.
