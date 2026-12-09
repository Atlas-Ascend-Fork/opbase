# aclGetScalarListSize

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:20:03.178Z pushedAt=2026-12-01T08:17:17.054Z nl=2 -->

## Function

Obtains the size of aclScalarList created by calling the [aclCreateScalarList](aclCreateScalarList.md) API.

## Prototype

```cpp
aclnnStatus aclGetScalarListSize(const aclScalarList *scalarList, uint64_t *size)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| scalarList | Input | Input aclScalarList. |
| size | Output | Size of the aclScalarList. |

## Return Values

0: success; others: failure. For the return code list, see [Common API Return Codes](public_interface_return_code.md).

Possible causes:

- If error code 161001 is returned, `scalarList` or `size` is a null pointer.

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Create an aclScalarList.
std::vector<aclScalar *> tempscalar{alpha1, alpha2};
aclScalarList *scalarList = aclCreateScalarList(tempscalar.data(), tempscalar.size());
...
// Obtain the size of scalarList.
uint64_t size = 0;
auto ret = aclGetScalarListSize(scalarList, &size); // The size of scalarList obtained here is 2.
...
// Destroy the aclScalarList.
ret = aclDestroyScalarList(scalarList);
```
