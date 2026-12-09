# EZ1008 Execution\_Error

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:53:13.934Z pushedAt=2026-12-01T08:17:17.778Z nl=2 -->

## Error Message

Below is the error format. The placeholder %s represents the operator name and the error cause in order:

```text
Failed to execute operator %s. Reason: %s.
```

The following is an error example:

```text
Failed to execute operator aclnnAdd_0_AddAiCore. Reason: The infershape function does not exist.
```

## Solution

1. If the tiling function does not exist, check whether the tiling function has been registered successfully.
2. If the tiling function fails to execute, check the implementation logic of the tiling function.
