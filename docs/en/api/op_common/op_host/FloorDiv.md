# FloorDiv

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:49:14.723Z pushedAt=2026-12-01T08:17:17.694Z nl=2 -->

## Function

Returns the quotient rounded-down to the nearest integer.

## Prototype

```cpp
template <typename T>
auto FloorDiv(T x, T y) -> typename std::enable_if<std::is_integral<T>::value, T>::type
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| x | Input | Dividend, must be a non-negative integer. |
| y | Input | Divisor, must be a non-negative integer. |

## Return Values

T: Returns the floor division result. If the divisor is **0**, the dividend is returned.

## Constraints

The divisor and dividend must be integers of the same type (excluding the `bool` type).
For negative inputs, the result is truncated toward zero as in C++ integer division, and the floor semantics is not guaranteed.

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
FloorDiv<int32_t>(10, 3)
```
