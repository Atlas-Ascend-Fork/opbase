# aclGetBoolArraySize

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:19:20.638Z pushedAt=2026-12-01T08:17:17.039Z nl=2 -->

## Function

Obtains the size of the aclBoolArray created by calling the [aclCreateBoolArray](aclCreateBoolArray.md) API.

## Prototype

```cpp
aclnnStatus aclGetBoolArraySize(const aclBoolArray *array, uint64_t *size)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| array | Input | Input aclBoolArray. |
| size | Output | Size of the aclBoolArray. |

## Return Values

0: success; others: failure. For the return code list, see [Common API Return Codes](public_interface_return_code.md).

Possible causes:

- If error code 161001 is returned, `array` or `size` is a null pointer.

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Create an aclBoolArray.
bool maskData[] = {true, false};
aclBoolArray *mask = aclCreateBoolArray(maskData, sizeof(maskData) / sizeof(maskData[0]));
...
// Obtain the mask size by calling aclGetBoolArraySize.
uint64_t size = 0;
auto ret = aclGetBoolArraySize(mask, &size);     // The obtained mask size is 2.
...
// Destroy the aclBoolArray.
ret = aclDestroyBoolArray(mask);
```
