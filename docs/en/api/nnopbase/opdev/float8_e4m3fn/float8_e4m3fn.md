# Float8E4M3FN

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:33:22.394Z pushedAt=2026-12-01T08:17:17.325Z nl=2 -->

The APIs described in this section are reserved and may be changed or deprecated in the future. Therefore, you are not advised to pay attention to or use these APIs.

**Table 1** API list

| API Definition | Function |
| --- | --- |
| FromBits() | Returns the tag used to construct a Float8E4M3FN object from a bit pattern. |
| Float8E4M3FN() | Default constructor of struct Float8E4M3FN, which initializes the object to zero. |
| Float8E4M3FN(uint8_t bits, FromBitsTag) | Constructor of struct Float8E4M3FN, which constructs the object from a raw bit pattern. |
| Float8E4M3FN(float v) | Constructor of struct Float8E4M3FN, which constructs the object from a float value. |
| operator float() | Converts Float8E4M3FN to float. |
| operator double() | Converts Float8E4M3FN to double. |
| Epsilon() | Returns the machine epsilon value of the Float8E4M3FN data type. |
| Highest() | Returns the maximum finite value of the Float8E4M3FN data type. |
| Lowest() | Returns the minimum finite value of the Float8E4M3FN data type. |
| MinPositiveNormal() | Returns the minimum positive normal number of the Float8E4M3FN data type. |
| IsZero() | Determines whether the current Float8E4M3FN value is zero. |
| IsNaN() | Determines whether the current Float8E4M3FN value is NaN. |
| IsInf() | Determines whether the current Float8E4M3FN value is infinite. |
| isinf(const Float8E4M3FN &a) | Determines whether the given Float8E4M3FN value a is infinite. |
| isnan(const Float8E4M3FN &a) | Determines whether the given Float8E4M3FN value a is NaN. |
| isfinite(const Float8E4M3FN &a) | Determines whether the given Float8E4M3FN value a is finite. |
| min() | Returns the minimum positive normal number of the Float8E4M3FN data type. |
| lowest() | Returns the minimum finite value of the Float8E4M3FN data type. |
| max() | Returns the maximum finite value of the Float8E4M3FN data type. |
| epsilon() | Returns the machine epsilon value of the Float8E4M3FN data type. |
| round_error() | Returns the maximum rounding error of the Float8E4M3FN data type. |
| infinity() | Returns the maximum finite value of the Float8E4M3FN data type (this data type has no infinite value). |
| quiet_NaN() | Returns the quiet NaN value of the Float8E4M3FN data type. |
| signaling_NaN() | Returns the quiet NaN value of the Float8E4M3FN data type (this data type has no signaling NaN value). |
| denorm_min() | Returns the minimum positive denormal value of the Float8E4M3FN data type. |
