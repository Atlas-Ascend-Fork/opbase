# SetDataType

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:29:19.718Z pushedAt=2026-12-01T08:17:17.243Z nl=2 -->

## Function

Sets the data type of an aclTensor.

## Prototype

```cpp
void SetDataType(op::DataType dataType)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| dataType | Input | The data type is `op::DataType` (`ge::DataType`), which sets the aclTensor to `dataType`. |

## Return Values

None

## Constraints

None

## Examples

```cpp
// Set the data type of input to int64.
void Func(aclTensor *input) {
    input->SetDataType(op::DataType::DT_INT64);
}
```
