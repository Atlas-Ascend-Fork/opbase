# CeilAlign

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:49:11.296Z pushedAt=2026-12-01T08:17:17.689Z nl=2 -->

## Function

Aligns upward to the nearest multiple of *align*.

## Prototype

```Cpp
template <typename T>
auto CeilAlign(T x, T align) -> typename std::enable_if<std::is_integral<T>::value, T>::type
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| x | Input | Value to be aligned upward. |
| align | Input | Alignment unit. |

## Return Values

`T`: Returns the value aligned upward to the nearest multiple of *align*. If *align* is **0**, **0** is returned. For nonnegative *x* and positive *align*, if the aligned result exceeds the maximum value of type `T`, the function returns `std::numeric_limits<T>::max()`. This value may not be a multiple of *align*. For example, `CeilAlign<uint8_t>(253, 8)` returns **255**.

## Constraints

The value to be aligned and the alignment unit must be integers of the same type (excluding the `bool` type).

## Examples

The following code is for reference only and should not be copied directly for execution:

```Cpp
CeilAlign<int32_t>(1000, 64)
```
