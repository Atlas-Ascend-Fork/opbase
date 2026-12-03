# EZ0035 Invalid\_Argument\_Tensor\_Format

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:57:22.162Z pushedAt=2026-12-01T08:17:17.882Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent the parameter name, operator name or API name, incorrect format, and error cause in order:

```text
Parameter %s of %s has incorrect format %s. Reason: %s.
```

The following is an error example:

```text
Parameter filter of aclnnConvolutionGetWorkspaceSize has incorrect format FRACTAL_Z_C04. Reason: The value of this parameter can be FRACTAL_Z_C04 only when the SoC version is Ascend950.
```

## Solution

Check whether the format of the input/output tensor meets the requirements.
