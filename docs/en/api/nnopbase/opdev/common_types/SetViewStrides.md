# SetViewStrides

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:30:23.174Z pushedAt=2026-12-01T08:17:17.269Z nl=2 -->

## Function

Sets `ViewStrides` of an `aclTensor`.

## Prototype

```cpp
void SetViewStrides(const op::Strides &strides)
```

```cpp
void SetViewStrides(op::Strides &&strides)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| strides | Input | The type is op::Strides, indicating the stride size of each dimension of the aclTensor. Negative values are not supported. |

## Return Values

void

## Constraints

None

## Examples

```cpp
// Expand the stride of the last dimension of input by 8 times.
void Func(aclTensor *input) {
    auto strides = input->GetViewStrides();
    if (strides.empty()) {
        return;
    }
    constexpr int64_t strideScale = 8;
    strides[strides.size() - 1] *= strideScale;
    input->SetViewStrides(strides);
}
```
