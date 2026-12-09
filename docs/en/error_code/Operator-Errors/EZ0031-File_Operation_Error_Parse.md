# EZ0031 File\_Operation\_Error\_Parse

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:57:01.267Z pushedAt=2026-12-01T08:17:17.873Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent the file path and the error cause in order:

```text
Failed to parse file %s. Reason: %s.
```

The following is an error example:

```text
Failed to parse file /home/ops-cv/build/tests/ut/op_host/aipp_ut_test_26.cfg. Reason: The AIPP operator configuration file does not contain configuration item aipp_mode.
```

## Solution

Modify the configuration file according to the specifications in the User Guide.
