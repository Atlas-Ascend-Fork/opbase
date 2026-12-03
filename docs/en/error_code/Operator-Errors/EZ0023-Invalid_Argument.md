# EZ0023 Invalid\_Argument

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:56:16.321Z pushedAt=2026-12-01T08:17:17.853Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent the parameter name, operator name or API name, the invalid tensor quantity value, and the error cause in order:

```text
Parameters %s of %s have invalid tensor nums %s. Reason: %s.
```

The following is an error example:

```text
Parameters lse and go of AttentionUpdate have invalid tensor nums 3 and 5. Reason: The number of tensors in input lse and go should be twice the attr sp, where sp is 2.
```

## Solution

Check whether the quantity of input or output tensors meets the condition based on the error cause.
