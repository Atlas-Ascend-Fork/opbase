# EZ0029 File\_Operation\_Error\_Invalid\_Path

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:56:46.982Z pushedAt=2026-12-01T08:17:17.868Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent the file path and the error cause, in order:

```text
Input path %s is invalid. Reason: %s.
```

The following is an error example:

```text
Input path ../aipp_ut_test_11.cfg is invalid. Reason: The file path contains invalid character '..'.
```

## Solution

Retry with a valid path.
