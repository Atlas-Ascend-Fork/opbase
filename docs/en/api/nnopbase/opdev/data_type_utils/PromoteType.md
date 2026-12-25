# PromoteType

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:32:02.076Z pushedAt=2026-12-01T08:17:17.299Z nl=2 -->

## Function

When parameters of different data types are used in an operation, the type to which the data types should be promoted for the computation is inferred. For example, when DT_FLOAT16 and DT_FLOAT are used in an operation, DT_FLOAT16 should be promoted to DT_FLOAT before the operation.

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

If the promoted data type cannot be inferred, the operation fails and DT\_UNDEFINED is returned.

## Constraints

None

## Examples

```cpp
// Check whether dtype can work with DT_FLOAT in an operation. If not, return in advance.
void Func(const ge::DataType dtype) {
    if (PromoteType(dtype, op::DataType::DT_FLOAT) == op::DataType::DT_UNDEFINED) {
        return;
    }
    // Perform the subsequent operator computation logic.
}
```
