# EZ0034 Config\_Error

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:57:18.589Z pushedAt=2026-12-01T08:17:17.880Z nl=2 -->

## Error Message

Below is the error message format. The placeholders %s represent, in order, the configuration value, configuration item, configuration file, and error cause:

```text
Values %s of configuration items %s in configuration file %s are invalid. Reason: %s.
```

The following is an error example:

```text
Values 256, 221 of configuration items src_image_size_h, src_image_size_w in configuration file /home/ops-cv/build/tests/ut/op_host/aipp_ut_test_28.cfg are invalid. Reason: When input_format is YUV420SP_U8, src_image_size_h and src_image_size_w must be even numbers.
```

## Solution

Modify the configuration file according to the specifications in the User Guide.
