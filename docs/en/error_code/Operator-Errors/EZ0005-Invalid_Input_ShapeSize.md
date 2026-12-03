# EZ0005 Invalid\_Input\_ShapeSize

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:54:37.453Z pushedAt=2026-12-01T08:17:17.812Z nl=2 -->

## Error Message

Below is the error message format. The placeholders %s represent, in order, the sequence number, the operator name or API name, the incorrect shape size value, and the correct shape size value:

```text
The %sth input of %s has incorrect shape size %s. It should be %s.
```

The following is an error example:

```text
The 1th input of Conv2D has incorrect shape size 3. It should be 4.
```

## Solution

Check whether the shape of the input tensor is correct.
