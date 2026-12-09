# EZ0025 Invalid\_Argument

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:56:26.913Z pushedAt=2026-12-01T08:17:17.858Z nl=2 -->

## Error Message

The error is reported as follows. The placeholders %s represent the parameter name, operator name or API name, incorrect list size value, and correct list size value in order:

```text
Parameter %s of %s has invalid list size %s. It should be %s.
```

The error report example is as follows:

```text
Parameter axes of SoftmaxV2 has incorrect element nums 2. It should be 1.
```

## Solution

Check whether the parameter list size is correct.
