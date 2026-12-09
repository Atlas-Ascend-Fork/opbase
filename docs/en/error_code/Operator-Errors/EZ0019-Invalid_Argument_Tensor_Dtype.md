# EZ0019 Invalid\_Argument\_Tensor\_Dtype

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:55:54.069Z pushedAt=2026-12-01T08:17:17.845Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent, in order, the parameter name, the operator name or API name, the incorrect data type value, and the data type correctness:

```text
Parameter %s of %s has incorrect dtype %s. It should be %s.
```

The following is an error example:

```text
Parameter softmax of SoftmaxGrad has incorrect dtype INT32. It should be FLOAT, FLOAT16 or BF16.
```

## Solution

Check whether the data type of the input or output tensor is correct.
