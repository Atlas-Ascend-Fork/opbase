# ToOpDataType

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:32:22.079Z pushedAt=2026-12-01T08:17:17.306Z nl=2 -->

## Function

Converts `aclDataType` to `op::DataType`.

## Prototype

```cpp
DataType ToOpDataType(aclDataType type)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| type | Input | Original data type `aclDataType` to be converted. |

## Return Values

`op::DataType` type

## Constraints

None

## Examples

```cpp
// Obtain the DataType enumeration corresponding to ACL_FLOAT.
void Func() {
    DataType type = ToOpDataType(ACL_FLOAT);
}
```
