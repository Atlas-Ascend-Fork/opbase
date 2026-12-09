# EZ1014 Execution\_Error

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:54:05.528Z pushedAt=2026-12-01T08:17:17.798Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent the parameter name and the error cause, respectively:

```text
Failed to execute operator %s. Reason: %s.
```

The following is an error example:

```text
Failed to execute operator aclnnFlashAttentionVarLenScore_0_FlashAttentionScore. Reason: Failed to execute inferShape.
```

## Solution

1. If the inferShape function does not exist, check whether the inferShape function has been registered successfully.
2. If the inferShape function fails to execute, check the implementation logic of the inferShape function.
