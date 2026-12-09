# HiFloat8

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:34:44.066Z pushedAt=2026-12-01T08:17:17.361Z nl=2 -->

The APIs described in this section are reserved and may be changed or deprecated in the future. Therefore, you are not advised to pay attention to or use these APIs.

**Table 1** API list

| API Definition | Function |
| --- | --- |
| FromBits() | Returns the tag used to construct a HiFloat8 object from a bit pattern. |
| HiFloat8() | Default constructor of struct HiFloat8, which initializes the object to zero. |
| HiFloat8(uint8_t bits, FromBitsTag) | Constructor of struct HiFloat8, which constructs an object from a raw bit pattern. |
| HiFloat8(float f32) | Constructor of struct HiFloat8, which constructs an object from a float value. |
| operator float() | Converts HiFloat8 to float. |
| IsNaN() | Checks whether the current HiFloat8 value is NaN. |
| IsInf() | Checks whether the current HiFloat8 value is infinite. |
| IsZero() | Checks whether the current HiFloat8 value is zero. |
| BitsFromFP32(uint32_t f32) | Converts an FP32 bit pattern to a HiFloat8 bit pattern. |
| isinf(const HiFloat8 &a) | Checks whether the given HiFloat8 value a is infinite. |
| isnan(const HiFloat8 &a) | Checks whether the given HiFloat8 value a is NaN. |
| isfinite(const HiFloat8 &a) | Checks whether the given HiFloat8 value a is finite. |
| min() | Returns the minimum positive normalized value of the HiFloat8 data type. |
| lowest() | Returns the minimum finite value of the HiFloat8 data type. |
| max() | Returns the maximum value of the HiFloat8 data type. |
| epsilon() | Returns the machine epsilon value of the HiFloat8 data type. |
| round_error() | Returns the maximum rounding error of the HiFloat8 data type. |
| infinity() | Returns the infinite value of the HiFloat8 data type. |
| quiet_NaN() | Returns the quiet NaN value of the HiFloat8 data type. |
| signaling_NaN() | Returns the signaling NaN value of the HiFloat8 data type. |
| denorm_min() | Returns the minimum positive denormalized value of the HiFloat8 data type. |
