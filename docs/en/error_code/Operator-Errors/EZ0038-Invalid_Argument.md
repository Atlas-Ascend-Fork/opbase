# EZ0038 Invalid\_Argument

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:57:39.759Z pushedAt=2026-12-01T08:17:17.889Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent, in order, the parameter name, the operator name or API name, the number of erroneous elements, and the error cause:

```text
Parameter %s of %s has incorrect element nums %s. Reason: %s.
```

The following is an error example:

```text
Parameter actualSequenceLengthKV of FusedInferAttentionScore has incorrect element nums 0. Reason: 
When layout is TND, actualSequenceLengthKV must be input and contain one or more elements.
```

## Solution

Set the element num of the parameter list to a value within the valid range required by the operator.
