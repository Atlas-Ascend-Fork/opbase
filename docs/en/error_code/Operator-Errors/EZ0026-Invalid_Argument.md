# EZ0026 Invalid\_Argument

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:56:36.219Z pushedAt=2026-12-01T08:17:17.863Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent, in order, the parameter name, the operator name or API name, the incorrect value, and the error cause:

```text
Parameter %s of %s has incorrect value %s. Reason: %s.
```

The following is an error example:

```text
Parameter output_size of UpsampleNearest3D has incorrect value (2147483648, 512, 512). Reason: Each value of output_size must be less than or equal to INT32_MAX.
```

## Solution

Check whether the parameter value is correct based on the error cause.
