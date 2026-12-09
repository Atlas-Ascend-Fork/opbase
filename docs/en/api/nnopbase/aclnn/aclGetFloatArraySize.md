# aclGetFloatArraySize

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:19:35.589Z pushedAt=2026-12-01T08:17:17.044Z nl=2 -->

## Function

Obtains the size of the aclFloatArray created by calling the [aclCreateFloatArray](aclCreateFloatArray.md) API.

## Prototype

```cpp
aclnnStatus aclGetFloatArraySize(const aclFloatArray *array, uint64_t *size)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| array | Input | Input aclFloatArray. |
| size | Output | Returned size of the aclFloatArray. |

## Return Values

0: success; others: failure. For the list of return codes, see [Common API Return Codes](public_interface_return_code.md).

Possible causes:

- If error code 161001 is returned, `array` or `size` is a null pointer.

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Create an aclFloatArray.
std::vector<float> scalesData = {1.0, 1.0, 2.0, 2.0};
aclFloatArray *scales = aclCreateFloatArray(scalesData.data(), scalesData.size());
...
// Use the aclGetFloatArraySize API to get the size of scales.
uint64_t size = 0;
auto ret = aclGetFloatArraySize(scales, &size); // The obtained size of scales is 4.
...
// Destroy the aclFloatArray.
ret = aclDestroyFloatArray(scales);
```
