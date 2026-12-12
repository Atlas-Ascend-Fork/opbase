# FloorAlign

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:49:14.565Z pushedAt=2026-12-01T08:17:17.692Z nl=2 -->

## Function

Aligns down to the nearest multiple of *align*.

## Prototype

```cpp
template <typename T>
auto FloorAlign(T x, T align) -> typename std::enable_if<std::is_integral<T>::value, T>::type
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| x | Input | Value to be aligned downward, must be a non-negative integer. |
| align | Input | Alignment unit, must be a non-negative integer. |

## Return Values

T: Returns the value aligned down with *align* as the unit. If *align* is **0**, **0** is returned.

## Constraints

The value to be aligned down and the alignment unit are of the same integral type (excluding the bool type).
For negative inputs, the result is truncated toward zero as in C++ integer division, and the downward alignment semantics is not guaranteed.

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
FloorAlign<int32_t>(12345, 4096)
```
