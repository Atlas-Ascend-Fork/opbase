# EZ3002 Unsupported\_Operator (Deprecated)

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:57:45.416Z pushedAt=2026-12-01T08:17:17.891Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent the operator type, operator information library name, and error cause in order:

```text
Optype [%s] of Ops kernel [%s] is unsupported. Reason: %s.
```

The following is an error example:

```text
Optype [Conv2D] of Ops kernel [AIcoreEngine] is unsupported. Reason: data type DT_FLOAT of input x is not supported.
```

## Solution

Submit an issue at <https://gitee.com/ascend> to request support, or remove this type of operator from the model.
