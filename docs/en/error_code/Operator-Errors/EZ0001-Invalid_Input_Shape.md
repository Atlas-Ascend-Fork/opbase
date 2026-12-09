# EZ0001 Invalid\_Input\_Shape

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:54:17.241Z pushedAt=2026-12-01T08:17:17.802Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent, in order, the sequence number, the operator name or API name, the incorrect shape value, and the correct shape value:

```text
The %sth input of %s has incorrect shape [%s]. It should be [%s].
```

The following is an error example:

```text
The 0th input of MatMulV2 has incorrect shape [2,128,256]. It should be [M, K].
```

## Solution

Check whether the shape of the input tensor is correct.
