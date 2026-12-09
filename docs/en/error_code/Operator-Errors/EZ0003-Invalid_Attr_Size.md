# EZ0003 Invalid\_Attr\_Size

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:54:27.783Z pushedAt=2026-12-01T08:17:17.809Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent the attribute name, the operator name or API name, the incorrect size value, and the correct size value in order:

```text
Attribute %s of %s has incorrect size %s. It should be %s.
```

The following is an error example:

```text
Attribute strides of ExtendConvTranspose has incorrect size 2. It should be 3. 
```

## Solution

Check whether the operator attribute is correct.
