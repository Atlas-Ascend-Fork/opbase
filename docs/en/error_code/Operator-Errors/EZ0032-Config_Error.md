# EZ0032 Config\_Error

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:57:11.322Z pushedAt=2026-12-01T08:17:17.878Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent the configuration value, configuration item, configuration file, and correct value in order:

```text
Value %s of configuration item %s in configuration file %s is invalid, it should be %s.
```

The following is an error example:

```text
Value NA of configuration item aipp_mode in configuration file /home/ops-cv/build/tests/ut/op_host/aipp_ut_test_27.cfg is invalid, it should be static or dynamic.
```

## Solution

Modify the configuration file according to the specifications in the User Guide.
