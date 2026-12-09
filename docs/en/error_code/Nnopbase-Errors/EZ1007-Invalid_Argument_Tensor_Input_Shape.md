# EZ1007 Invalid\_Argument\_Tensor\_Input\_Shape

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:53:09.046Z pushedAt=2026-12-01T08:17:17.788Z nl=2 -->

## Error Message

Below is the error message format. The placeholders %s represent the input parameter Shape value, operator name, dim value, and error cause in order:

```text
Shape %s of the tensor of operator %s has incorrect dimension %s. Reason: %s.
```

The following is an error example:

```text
Shape [4, 2] of the tensor of operator aclnnAdd_0 has incorrect dimension 2. Reason: The tensor whose shape is [4, 2] and the tensor whose shape is [4, 3] do not meet the broadcast condition.
```

## Solution

Locate the problem based on the hint in Reason and provide the correct input.
