# EZ0006 Invalid\_Input\_Format

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:54:45.353Z pushedAt=2026-12-01T08:17:17.814Z nl=2 -->

## Error Message

Below is the error message format. The placeholders %s represent, in order, the parameter name, the operator name or API name, the incorrect format value, and the correct format value:

```text
Input parameter %s of %s has incorrect format %s. It should be %s.
```

The following is an error example:

```text
Input parameter x of BatchNorm has incorrect format NHWC. It should be NCHW. 
```

## Solution

Modify the parameter value as prompted by the error message.
