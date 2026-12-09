# EZ1010 Invalid\_Argument

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:53:27.599Z pushedAt=2026-12-01T08:17:17.783Z nl=2 -->

## Error Message

Below is the error message format. The placeholder %s represents the parameter value, parameter name, and error cause in order:

```text
Value %s for parameter %s is invalid. Reason: %s.
```

The following is an error example:

```text
Value 0 for parameter workspaceLen is invalid. Reason: The passed workspace size 0 does not meet the workspace size 1024 actually required by the operator.
```

## Solution

Adjust the parameter value according to the hint in Reason.
