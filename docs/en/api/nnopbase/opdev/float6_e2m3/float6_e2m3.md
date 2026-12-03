# Float6E2M3

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:33:05.984Z pushedAt=2026-12-01T08:17:17.323Z nl=2 -->

The APIs described in this section are reserved and may be changed or deprecated in the future. Therefore, you are not advised to pay attention to or use these APIs.

**Table 1** API list

| API Definition | Function |
| --- | --- |
| FromBits() | Returns the tag used to construct a Float6E2M3 object from a bit pattern. |
| Float6E2M3() | Default constructor of struct Float6E2M3, which initializes the object to zero. |
| Float6E2M3(uint8_t bits, FromBitsTag) | Constructor of struct Float6E2M3, which constructs an object from a raw bit pattern. |
| Float6E2M3(float v) | Constructor of struct Float6E2M3, which constructs an object from a float value. |
| operator float() | Converts Float6E2M3 to float. |
| operator double() | Converts Float6E2M3 to double. |
| Epsilon() | Returns the machine epsilon of the Float6E2M3 data type. |
| Highest() | Returns the highest finite value of the Float6E2M3 data type. |
| Lowest() | Returns the lowest finite value of the Float6E2M3 data type. |
| MinPositiveNormal() | Returns the smallest positive normal number of the Float6E2M3 data type. |
| IsZero() | Determines whether the current Float6E2M3 value is zero. |
| IsNaN() | Determines whether the current Float6E2M3 value is NaN. |
| IsInf() | Determines whether the current Float6E2M3 value is infinite. |
| isinf(const Float6E2M3 &a) | Determines whether the given Float6E2M3 value a is infinite. |
| isnan(const Float6E2M3 &a) | Determines whether the given Float6E2M3 value a is NaN. |
| isfinite(const Float6E2M3 &a) | Determines whether the given Float6E2M3 value a is finite. |
| min() | Returns the smallest positive normal number of the Float6E2M3 data type. |
| lowest() | Returns the lowest finite value of the Float6E2M3 data type. |
| max() | Returns the highest finite value of the Float6E2M3 data type. |
| epsilon() | Returns the machine epsilon of the Float6E2M3 data type. |
| round_error() | Returns the maximum rounding error of the Float6E2M3 data type. |
| infinity() | Returns the highest finite value of the Float6E2M3 data type (this data type has no infinite value). |
| quiet_NaN() | Returns the zero value of the Float6E2M3 data type (this data type has no quiet NaN value). |
| signaling_NaN() | Returns the zero value of the Float6E2M3 data type (this data type has no signaling NaN value). |
| denorm_min() | Returns the smallest positive denormalized value of the Float6E2M3 data type. |
