# HiFloat4

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:34:47.218Z pushedAt=2026-12-01T08:17:17.364Z nl=2 -->

The APIs described in this section are reserved and may be changed or deprecated in the future. Therefore, you are not advised to pay attention to or use these APIs.

**Table 1** API list

| API Definition | Function |
| --- | --- |
| FromBits() | Returns the tag used to construct a HiFloat4 object from a bit pattern. |
| HiFloat4() | Default constructor of struct HiFloat4, which initializes the object to zero. |
| HiFloat4(uint8_t bits, FromBitsTag) | Constructor of struct HiFloat4, which constructs an object from a raw bit pattern. |
| HiFloat4(float v) | Constructor of struct HiFloat4, which constructs an object from a float value. |
| operator float() | Converts HiFloat4 to float. |
| operator double() | Converts HiFloat4 to double. |
| Epsilon() | Returns the machine epsilon value of the HiFloat4 data type. |
| Highest() | Returns the maximum finite value of the HiFloat4 data type. |
| Lowest() | Returns the minimum finite value of the HiFloat4 data type. |
| MinPositiveNormal() | Returns the minimum positive normal value of the HiFloat4 data type. |
| IsZero() | Determines whether the current HiFloat4 value is zero. |
| IsNaN() | Determines whether the current HiFloat4 value is NaN. |
| IsInf() | Determines whether the current HiFloat4 value is infinite. |
| isinf(const HiFloat4 &a) | Determines whether the given HiFloat4 value a is infinite. |
| isnan(const HiFloat4 &a) | Determines whether the given HiFloat4 value a is NaN. |
| isfinite(const HiFloat4 &a) | Determines whether the given HiFloat4 value a is finite. |
| min() | Returns the minimum positive normal value of the HiFloat4 data type. |
| lowest() | Returns the minimum finite value of the HiFloat4 data type. |
| max() | Returns the maximum finite value of the HiFloat4 data type. |
| epsilon() | Returns the machine epsilon value of the HiFloat4 data type. |
| round_error() | Returns the maximum rounding error of the HiFloat4 data type. |
| infinity() | Returns the maximum finite value of the HiFloat4 data type (this data type has no infinite value). |
| quiet_NaN() | Returns the zero value of the HiFloat4 data type (this data type has no quiet NaN value). |
| signaling_NaN() | Returns the zero value of the HiFloat4 data type (this data type has no signaling NaN value). |
| denorm_min() | Returns the minimum positive denormalized value of the HiFloat4 data type. |
