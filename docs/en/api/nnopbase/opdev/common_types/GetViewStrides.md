# GetViewStrides

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:28:25.818Z pushedAt=2026-12-01T08:17:17.227Z nl=2 -->

## Function

Obtains `ViewStrides` of an `aclTensor`.

## Prototype

```cpp
const op::Strides& GetViewStrides() const
```

## Parameters

None

## Return Values

Returns const op::Strides&, referencing the view strides held by the Tensor. The returned reference does not extend the lifetime of the Tensor; the example copies by value to obtain an independent object.

## Constraints

None

## Examples

```cpp
// Obtain the ViewStrides of input and print the stride size of each dimension in turn.
void Func(const aclTensor *input) {
    auto strides = input->GetViewStrides();
    for (int64_t stride : strides) {
        std::cout << stride << std::endl;
    }
}
```
