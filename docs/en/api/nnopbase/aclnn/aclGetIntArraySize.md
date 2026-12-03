# aclGetIntArraySize

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:19:58.213Z pushedAt=2026-12-01T08:17:17.051Z nl=2 -->

## Function

Obtains the size of the aclIntArray created by calling the [aclCreateIntArray](aclCreateIntArray.md) API.

## Prototype

```cpp
aclnnStatus aclGetIntArraySize(const aclIntArray *array, uint64_t *size)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| array | Input | Input aclIntArray. |
| size | Output | Size of the aclIntArray. |

## Return Values

0: success; others: failure. For the list of return codes, see [Common API Return Codes](public_interface_return_code.md).

Possible causes:

- If error code 161001 is returned, `array` or `size` is a null pointer.

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Create an aclIntArray.
std::vector<int64_t> valueData = {1, 1, 2, 3};
aclIntArray *valueArray = aclCreateIntArray(valueData.data(), valueData.size());
...
// Obtain the size of valueArray by calling aclGetIntArraySize.
uint64_t size = 0;
auto ret = aclGetIntArraySize(valueArray, &size); // The obtained size of valueArray is 4.
...
// Destroy the aclIntArray.
ret = aclDestroyIntArray(valueArray);
```
