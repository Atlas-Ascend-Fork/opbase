# EZ0020 Invalid\_Argument\_Tensor\_Dtype

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:56:02.848Z pushedAt=2026-12-01T08:17:17.847Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent the parameter name, the operator name or API name, the incorrect data type value, and the error cause, in that order:

```text
Parameter %s of %s has incorrect dtype %s. Reason: %s.
```

The following is an example of the error:

```text
Parameter k_cache of KvRmsNormRopeCache has incorrect dtype FLOAT16. Reason: The dtype of input k_cache should be INT8, HIFLOAT8, FLOAT8_E4M3FN or FLOAT8_E5M2, or the same as the dtype of input kv.
```

## Solution

Check whether the data type of the input or output tensor meets the condition based on the error cause.
