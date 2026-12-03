# EZ1003 File\_Operation\_Error\_Open

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:52:41.123Z pushedAt=2026-12-01T08:17:17.766Z nl=2 -->

## Error Message

Below is the error format. The placeholder %s represents the file name and the error cause in order:

```text
Failed to open file %s. Reason: %s.
```

The following is an error example:

```text
Failed to open file /home/developer/Ascend/cann-9.0.0/opp/built-in/op_impl/ai_core/tbe/kernel/ascendxxxx/ops_legacy/add/Add_41dadce325b0f810d03359af2a38990b_high_performance.json. Reason: Permission denied.
```

## Solution

Locate the problem based on the hint in Reason and provide the correct file.
