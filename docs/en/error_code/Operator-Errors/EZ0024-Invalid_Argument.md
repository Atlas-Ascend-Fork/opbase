# EZ0024 Invalid\_Argument

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:56:24.921Z pushedAt=2026-12-01T08:17:17.856Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent the parameter name, operator name or API name, error value, and correct value in order:

```text
Parameter %s of %s has incorrect value %s. It should be %s.
```

Error example 1:

```text
Parameter update_type of AttentionUpdate has incorrect value 2. It should be 0 or 1.
```

Error example 2:

```text
Parameter sp of operator AttentionUpdate has incorrect value 17. It should be in range of [1, 16].
```

## Solution

Check whether the parameter value is correct.
