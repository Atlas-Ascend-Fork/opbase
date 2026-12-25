# CheckType

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:30:40.649Z pushedAt=2026-12-01T08:17:17.275Z nl=2 -->

## Function

Determines whether a specified data type is in the valid data type list. Returns `true` if it is found in the list, otherwise, returns `false`.

## Prototype

```cpp
bool CheckType(const DataType dtype, const std::initializer_list<DataType>& validTypes)

template <size_t N>
bool CheckType(const DataType dtype, const std::array<DataType, N>& validTypes)

bool CheckType(const DataType dtype, const std::vector<DataType>& validTypes)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| dtype | Input | Data type to be checked. |
| validTypes | Input | Valid data type list, of type `std::initializer_list<DataType>`, `std::array<DataType, N>`, or `std::vector<DataType>`. |

## Return Values

Returns `true` if `dtype` is in the valid data type list, otherwise, returns `false`. The three overloads behave consistently: all use linear search and return `true` as soon as `dtype` is matched in the list. An empty list returns `false`.

## Constraints

None

## Examples

```cpp
// Validate whether dtype is float16 or float32. Return early if not.
void Func(const ge::DataType dtype) {
    if (!op::CheckType(dtype, {ge::DataType::DT_FLOAT16, ge::DataType::DT_FLOAT})) {
        return;
    }
    // Perform subsequent operator calculation logic.
}

// Validate using a compile-time fixed data type list (std::array).
void FuncArray(const ge::DataType dtype) {
    static constexpr std::array<ge::DataType, 2> validTypes = {
        ge::DataType::DT_FLOAT16, ge::DataType::DT_FLOAT};
    if (!op::CheckType(dtype, validTypes)) {
        return;
    }
    // Perform subsequent operator computation logic.
}
```
