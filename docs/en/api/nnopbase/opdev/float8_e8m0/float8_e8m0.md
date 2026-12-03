# Float8E8M0

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:33:27.361Z pushedAt=2026-12-01T08:17:17.333Z nl=2 -->

The APIs described in this section are reserved and may be changed or deprecated in the future. Therefore, you are not advised to pay attention to or use these APIs.

**Table 1** API list

| API Definition | Function |
| --- | --- |
| FromBits() | Returns the tag used to construct a Float8E8M0 object from a bit pattern. |
| Float8E8M0() | Default constructor of struct Float8E8M0, which initializes the object to zero. |
| Float8E8M0(uint8_t bits, FromBitsTag) | Constructor of struct Float8E8M0, which constructs an object from a raw bit pattern. |
| Float8E8M0(float v) | Constructor of struct Float8E8M0, which constructs an object from a float value. |
| operator float() | Converts Float8E8M0 to float. |
| operator double() | Converts Float8E8M0 to double. |
| Epsilon() | Returns the machine epsilon value of the Float8E8M0 data type. |
| Highest() | Returns the maximum value of the Float8E8M0 data type. |
| Lowest() | Returns the minimum positive value of the Float8E8M0 data type (unsigned format). |
| MinPositive() | Returns the minimum positive value of the Float8E8M0 data type. |
| IsZero() | Determines whether the current Float8E8M0 value is zero. |
| IsNaN() | Determines whether the current Float8E8M0 value is NaN. |
| IsInf() | Determines whether the current Float8E8M0 value is infinite. |
| GetExponent() | Obtains the unbiased exponent value of the current Float8E8M0 value. |
| isinf(const Float8E8M0 &a) | Determines whether the given Float8E8M0 value a is infinite. |
| isnan(const Float8E8M0 &a) | Determines whether the given Float8E8M0 value a is NaN. |
| isfinite(const Float8E8M0 &a) | Determines whether the given Float8E8M0 value a is finite. |
| min() | Returns the minimum positive value of the Float8E8M0 data type. |
| lowest() | Returns the minimum positive value of the Float8E8M0 data type (unsigned format). |
| max() | Returns the maximum value of the Float8E8M0 data type. |
| epsilon() | Returns the machine epsilon value of the Float8E8M0 data type. |
| round_error() | Returns the maximum rounding error of the Float8E8M0 data type. |
| infinity() | Returns the maximum finite value of the Float8E8M0 data type (this data type has no infinite value). |
| quiet_NaN() | Returns the quiet NaN value of the Float8E8M0 data type. |
| signaling_NaN() | Returns the quiet NaN value of the Float8E8M0 data type (this data type has no signaling NaN value). |
| denorm_min() | Returns the minimum positive denormalized value of the Float8E8M0 data type. |
