# ToAclDataType

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:32:19.539Z pushedAt=2026-12-01T08:17:17.304Z nl=2 -->

## Function

Converts `op::DataType` to `aclDataType`.

## Prototype

```cpp
aclDataType ToAclDataType(DataType type)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| type | Input | Original data type `op::DataType` to be converted. |

## Return Values

`aclDataType` type.

## Constraints

None

## Examples

```cpp
// Obtain the aclDataType enumeration corresponding to DT_FLOAT.
void Func() {
    aclDataType type = ToAclDataType(op::DataType::DT_FLOAT);
}
```
