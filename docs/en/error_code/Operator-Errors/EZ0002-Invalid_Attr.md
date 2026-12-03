# EZ0002 Invalid\_Attr

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:54:22.047Z pushedAt=2026-12-01T08:17:17.804Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent the attribute name, operator name or API name, invalid attribute value, and correct attribute value in order:

```text
Attribute %s of %s has incorrect value %s. It should be %s.
```

The following is an error example:

```text
Attribute dim of KthValue has incorrect value 5. It should be [-3, 2].
```

## Solution

Check whether the operator attributes are correct.
