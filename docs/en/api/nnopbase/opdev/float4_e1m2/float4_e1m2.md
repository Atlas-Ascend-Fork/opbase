# Float4E1M2

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:32:53.272Z pushedAt=2026-12-01T08:17:17.317Z nl=2 -->

The APIs described in this section are reserved and may be changed or deprecated in the future. Therefore, you are not advised to pay attention to or use these APIs.

**Table 1** API list

| API Definition | Function |
| --- | --- |
| FromBits() | Returns the tag used to construct a Float4E1M2 object from a bit pattern. |
| Float4E1M2() | Default constructor of struct Float4E1M2, which initializes the object to zero. |
| Float4E1M2(uint8_t bits, FromBitsTag) | Constructor of struct Float4E1M2, which constructs an object from a raw bit pattern. |
| Float4E1M2(float v) | Constructor of struct Float4E1M2, which constructs an object from a float value. |
| operator float() | Converts Float4E1M2 to float. |
| operator double() | Converts Float4E1M2 to double. |
| Epsilon() | Returns the machine epsilon value of the Float4E1M2 data type. |
| Highest() | Returns the maximum finite value of the Float4E1M2 data type. |
| Lowest() | Returns the minimum finite value of the Float4E1M2 data type. |
| MinPositiveNormal() | Returns the minimum positive normal value of the Float4E1M2 data type. |
| IsZero() | Determines whether the current Float4E1M2 value is zero. |
| IsNaN() | Determines whether the current Float4E1M2 value is NaN. |
| IsInf() | Determines whether the current Float4E1M2 value is infinite. |
| isinf(const Float4E1M2 &a) | Determines whether the given Float4E1M2 value a is infinite. |
| isnan(const Float4E1M2 &a) | Determines whether the given Float4E1M2 value a is NaN. |
| isfinite(const Float4E1M2 &a) | Determines whether the given Float4E1M2 value a is finite. |
| min() | Returns the minimum positive normal value of the Float4E1M2 data type. |
| lowest() | Returns the minimum finite value of the Float4E1M2 data type. |
| max() | Returns the maximum finite value of the Float4E1M2 data type. |
| epsilon() | Returns the machine epsilon value of the Float4E1M2 data type. |
| round_error() | Returns the maximum rounding error of the Float4E1M2 data type. |
| infinity() | Returns the maximum finite value of the Float4E1M2 data type (this data type has no infinite value). |
| quiet_NaN() | Returns the zero value of the Float4E1M2 data type (this data type has no quiet NaN value). |
| signaling_NaN() | Returns the zero value of the Float4E1M2 data type (this data type has no signaling NaN value). |
| denorm_min() | Returns the minimum positive denormalized value of the Float4E1M2 data type. |
