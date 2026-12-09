# EZ0030 File\_Operation\_Error\_Open

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:56:56.793Z pushedAt=2026-12-01T08:17:17.870Z nl=2 -->

## Error Message

Below is the error message format. The placeholders %s represent the file path and the error cause in order:

```text
Failed to open file %s. Reason: %s.
```

The following is an error example:

```text
Failed to open file /home/ops-cv/build/tests/ut/op_host/aipp_ut_test_NA.cfg. Reason: [Errno 2] No such file or directory.
```

## Solution

1. Configure the file path correctly.

2. Configure the file permissions correctly.

3. Reinstall the software package.
