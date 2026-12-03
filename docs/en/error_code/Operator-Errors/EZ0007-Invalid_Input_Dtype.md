# EZ0007 Invalid\_Input\_Dtype

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:54:55.531Z pushedAt=2026-12-01T08:17:17.818Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent the parameter name, operator name or API name, incorrect data type value, and correct data type value in order:

```text
Input parameter %s of %s has incorrect dtype %s. It should be %s.
```

The following is an error example:

```text
Input parameter sink of aclnnFlashAttentionScore has incorrect dtype INT32. It should be FLOAT. 
```

## Solution

Modify the parameter value according to the error message.
