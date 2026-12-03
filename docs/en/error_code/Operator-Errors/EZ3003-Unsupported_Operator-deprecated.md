# EZ3003 Unsupported\_Operator (Deprecated)

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:57:45.670Z pushedAt=2026-12-01T08:17:17.894Z nl=2 -->

## Error Message

Below is the error message format. The placeholders %s represent the operator name and operator type in order:

```text
No supported Ops kernel and engine are found for [%s], optype [%s].
```

The following is an error example:

```text
No supported Ops kernel and engine are found for [Conv2D_1], optype [Conv2D].
```

## Solution

1. Check whether the OPP component is installed correctly.
2. Submit an issue to request support for this operator type.
