# EZ0027 Invalid\_Argument

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:56:36.622Z pushedAt=2026-12-01T08:17:17.861Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent the parameter name, operator name or API name, error value, and error cause in order:

```text
Parameters %s of %s have incorrect values %s. Reason: %s.
```

The following is an error example:

```text
Parameters align_corners and half_pixel_centers of ResizeNearestNeighborV2Grad have incorrect values true and true. Reason: The values of attributes align_corners and half_pixel_centers cannot be true at the same time.
```

## Solution

Check whether the parameter value meets the condition based on the error cause.
