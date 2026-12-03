# PromoteType

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:37:50.088Z pushedAt=2026-12-01T08:17:17.434Z nl=2 -->

**Note: This API will be deprecated in future releases. Use the latest [PromoteType](../data_type_utils/PromoteType.md) API instead.**

## Function

Determines the target data type that parameters should be promoted to when performing operations with different data types. For example, when performing an operation between `Float16` and `Float32`, the `Float16` value should first be promoted to `Float32`.

## Prototype

```cpp
ge::DataType PromoteType(ge::DataType type_a, ge::DataType type_b)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| type_a | Input | Data type of the first parameter. |
| type_b | Input | Data type of the second parameter. |

## Return Values

If the promoted data type cannot be determined, the operation fails and DT\_UNDEFINED is returned.

## Constraints

None

## Examples

```cpp
// Determine whether dtype can be computed with Float32. If not, return.
void Func(const DataType dtype) {
    if (PromoteType(dtype, DT_FLOAT) == DT_UNDEFINED) {
        return;
    }
}
```
