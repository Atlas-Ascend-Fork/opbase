# IsContiguous

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:42:03.115Z pushedAt=2026-12-01T08:17:17.520Z nl=2 -->

## Function

Checks if an input tensor is contiguous.

## Prototype

```cpp
bool IsContiguous(const aclTensor *tensor)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| tensor | Input | Tensor to be checked. |

## Return Values

If the tensor is contiguous, **true** is returned. Otherwise, **false** is returned.

## Constraints

- A non-null tensor must be passed in.
- In null pointer use cases, **true** is returned and the following error message is displayed: check tensor != nullptr failed.

## Examples

```cpp
// Return when the tensor is non-contiguous.
void Func(aclTensor *tensor) {
    if (!IsContiguous(tensor)) {
        return;
    }
}
```
