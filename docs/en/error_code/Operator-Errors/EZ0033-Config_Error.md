# EZ0033 Config\_Error

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:57:06.171Z pushedAt=2026-12-01T08:17:17.876Z nl=2 -->

## Error Message

Below is the error message format. The placeholders %s represent the configuration value, configuration item, configuration file, and error cause in order:

```text
Value %s of configuration item %s in configuration file %s is invalid. Reason: %s.
```

The following is an error example:

```text
Value true of configuration item ax_swap_switch in configuration file /home/ops-cv/build/tests/ut/op_host/aipp_ut_test_05.cfg is invalid. Reason: If the format of the input images is not XRGB888_U8, the value of this configuration item must be 'false'.
```

## Solution

Modify the configuration file according to the specifications in the User Guide.
