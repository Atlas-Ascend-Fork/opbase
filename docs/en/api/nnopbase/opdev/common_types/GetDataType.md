# GetDataType

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:27:30.456Z pushedAt=2026-12-01T08:17:17.206Z nl=2 -->

## Function

Obtains the data type of an aclTensor.

## Prototype

```cpp
op::DataType GetDataType() const
```

## Parameters

None

## Return Values

`op::DataType` (that is, `ge::DataType`), which indicates the data type of elements in aclTensor, such as float16 or float32.

> **Note**: For details about `ge::DataType`, see "ge Namespace > DataType" in [*Basic Data Structures and APIs*](https://www.hiascend.com/en/document/redirect/CannCommunitybasicopapi).

## Constraints

None

## Examples

```cpp
// Obtain the data type of input.
void Func(const aclTensor *input) {
    op::DataType dataType = input->GetDataType();
}
```
