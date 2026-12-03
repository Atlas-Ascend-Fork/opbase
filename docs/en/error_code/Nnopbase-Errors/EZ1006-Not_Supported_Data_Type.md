# EZ1006 Not\_Supported\_Data\_Type

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:53:05.722Z pushedAt=2026-12-01T08:17:17.776Z nl=2 -->

## Error Message

Below is the error format. The placeholders %s represent the operator name, data type, and value range in order:

```text
Operator %s does not support data type %s. The supported data type range is %s.
```

The following is an error example:

```text
Operator aclnnAdd_0_AddAiCore does not support data type DT_DUAL(25). The supported data type range is [DT_FLOAT(0), DT_FLOAT16(1), DT_INT8(2), DT_INT32(3), DT_UINT8(4), DT_INT16(6), DT_UINT16(7), DT_UINT32(8), DT_INT64(9), DT_UINT64(10), DT_DOUBLE(11), DT_BOOL(12), DT_COMPLEX64(16), DT_COMPLEX128(17), DT_BF16(27), DT_HIFLOAT8(34), DT_FLOAT8_E5M2(35), DT_FLOAT8_E4M3FN(36), DT_FLOAT8_E8M0(37), DT_FLOAT6_E3M2(38), DT_FLOAT6_E2M3(39), DT_FLOAT4_E2M1(40), DT_FLOAT4_E1M2(41), DT_HIFLOAT4(42)].
```

## Solution

Modify the data type as prompted by the error message.
