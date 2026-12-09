# EZ0017 Invalid\_Argument\_Tensor\_Format

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:55:45.125Z pushedAt=2026-12-01T08:17:17.841Z nl=2 -->

## Error Message

Below is the error message format. The placeholders %s represent the parameter name, operator name or API name, incorrect format value, and correct format value in order:

```text
Parameter %s of %s has incorrect format %s. It should be %s.
```

The following is an error example:

```text
Parameter x of ResizeBilinearV2 has incorrect format ND. It should be NCHW or NHWC.
```

## Solutions

Check whether the format of the input or output tensor is correct.
