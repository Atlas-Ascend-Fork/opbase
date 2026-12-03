# aclGetTensorListSize

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:20:23.194Z pushedAt=2026-12-01T08:17:17.059Z nl=2 -->

## Function

Obtains the size of the aclTensorList created by calling the [aclCreateTensorList](aclCreateTensorList.md) API.

## Prototype

```cpp
aclnnStatus aclGetTensorListSize(const aclTensorList *tensorList, uint64_t *size)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| tensorList | Input | Input aclTensorList. |
| size | Output | Size of the aclTensorList. |

## Return Values

0: success; others: failure. For the list of return codes, see [Common API Return Codes](public_interface_return_code.md).

Possible causes:

- If error code 161001 is returned, `tensorList` or `size` is a null pointer.

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Create an aclTensorList.
std::vector<aclTensor *> tmp{input1, input2};
aclTensorList* tensorList = aclCreateTensorList(tmp.data(), tmp.size());
...
// Obtain the size of the tensorList.
uint64_t size = 0;
auto ret = aclGetTensorListSize(tensorList, &size); // The size of the tensorList obtained here is 2.
...
// Destroy the aclTensorList.
ret = aclDestroyTensorList(tensorList);
```
