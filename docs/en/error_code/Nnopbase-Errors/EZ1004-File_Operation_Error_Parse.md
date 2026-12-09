# EZ1004 File\_Operation\_Error\_Parse

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:52:47.136Z pushedAt=2026-12-01T08:17:17.769Z nl=2 -->

## Error Message

Below is the error format. The placeholder %s represents the file name and the error reason in order:

```text
Failed to parse file %s. Reason: %s.
```

The following is an error example:

```text
Failed to parse file /home/developer/Ascend/cann-9.0.0/opp/built-in/op_impl/ai_core/tbe//kernel/ascendxxxx/ops_legacy/add/Add_41dadce325b0f810d03359af2a38990b_high_performance.json. Reason: [json.exception.parse_error.101] parse error at line 4, column 14: syntax error while parsing object - unexpected string literal; expected '}'.
```

## Solution

Locate the problem based on the prompt in Reason and provide the correct file.
