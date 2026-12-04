# CeilDiv

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:49:15.901Z pushedAt=2026-12-01T08:17:17.697Z nl=2 -->

## Function

Performs ceiling division.

## Prototype

```cpp
template <typename T>
auto CeilDiv(T x, T y) -> typename std::enable_if<std::is_signed<T>::value, T>::type;
template <typename T>
auto CeilDiv(T x, T y) -> typename std::enable_if<std::is_unsigned<T>::value, T>::type;
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| x | Input | Dividend. |
| y | Input | Divisor. |

## Return Values

T: Returns the ceiling division result. If the divisor is **0**, the dividend is returned.

## Constraints

The divisor and dividend must be integers of the same type (excluding the `bool` type).

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
CeilDiv<int32_t>(5000, 4096)
```
