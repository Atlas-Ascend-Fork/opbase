# ToString

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:32:34.604Z pushedAt=2026-12-01T08:17:17.312Z nl=2 -->

## Function

Serializes a set of data types into a string. An empty list returns "[]". A non-empty list in the `initializer_list` version returns a string such as "[DT_FLOAT,DT_INT8,]", where each element is followed by a comma (with a trailing comma). A non-empty list in the `array` and `vector` versions returns a string such as "[DT_FLOAT,DT_INT8]", where elements are separated by commas, with no trailing comma.

## Prototype

```cpp
ge::AscendString ToString(const std::initializer_list<DataType>& dataTypes)

template <size_t N>
ge::AscendString ToString(const std::array<DataType, N>& dataTypes)

ge::AscendString ToString(const std::vector<DataType>& dataTypes)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| dataTypes | Input | List of data types to be serialized. The type is `std::initializer_list<DataType>`, `std::array<DataType, N>`, or `std::vector<DataType>`. |

## Return Values

Returns the serialized string. The type is `ge::AscendString`. An empty list returns "[]". The output format of a non-empty list differs between versions:

- `initializer_list` version: Returns "[DT_FLOAT,DT_INT8,]", where each element is followed by a comma (with a trailing comma).
- `array` and `vector` versions: Returns "[DT_FLOAT,DT_INT8]", where elements are separated by commas, with no trailing comma.

> **Note**: The output format of the `array`/`vector` versions differs from that of the `initializer_list` version. This is a design decision: the new overloads fix the trailing comma, while the `initializer_list` version keeps the original format to avoid breaking existing logs.

## Constraints

None

## Examples

```cpp
// Serialize a set of data types into a string.
void Func() {
    ge::AscendString typeStr = ToString({op::DataType::DT_FLOAT, op::DataType::DT_INT8});
    // The content of typeStr is "[DT_FLOAT,DT_INT8,]".
}

// Use std::array or std::vector for serialization (no trailing comma).
void FuncContainer() {
    ge::AscendString arrStr = ToString(std::array<ge::DataType, 2>{op::DataType::DT_FLOAT, op::DataType::DT_INT8});
    // The content of arrStr is "[DT_FLOAT,DT_INT8]".

    ge::AscendString vecStr = ToString(std::vector<ge::DataType>{op::DataType::DT_FLOAT, op::DataType::DT_INT8});
    // The content of vecStr is "[DT_FLOAT,DT_INT8]".
}
```
