# aclGetDataType

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:19:25.790Z pushedAt=2026-12-01T08:17:17.041Z nl=2 -->

## Function

Obtains the data type of an aclTensor. aclTensor is created by calling the [aclCreateTensor](aclCreateTensor.md) API.

## Prototype

```cpp
aclnnStatus aclGetDataType(const aclTensor *tensor, aclDataType *dataType)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| tensor | Input | Input aclTensor. |
| dataType | Output | Returned data type of the aclTensor. |

## Return Values

0: success; others: failure. For the return code list, see [Common API Return Codes](public_interface_return_code.md).

Possible causes:

- If error code 161001 is returned, `tensor` or `dataType` is a null pointer.

## Constraints

None

## Examples

Assume that there is an aclTensor object (xTensor). Obtain its attributes such as the data type, data layout format, dimension, stride, and offset, and create an aclTensor object (yTensor) based on these attributes.

The following code is for reference only and should not be copied directly for execution:

```cpp
// 1. Create xTensor.
int64_t xViewDims[] = {2, 4};       
int64_t xStridesValue[] = {4, 1};  // Stride 4 for dimension 1 and stride 1 for dimension 2.
int64_t xStorageDims[] = {2, 4};    
aclTensor *xTensor = aclCreateTensor(xViewDims, 2, ACL_FLOAT16, xStridesValue, 0, ACL_FORMAT_ND, xStorageDims, 2, nullptr);

// 2. Obtain the attribute values of xTensor.
// Obtain the logical shape of xTensor. viewDims is {2, 4} and viewDimsNum is 2.
int64_t *viewDims = nullptr;
uint64_t viewDimsNum = 0;
auto ret = aclGetViewShape(xTensor, &viewDims, &viewDimsNum);
// Obtain the data type of xTensor, which is ACL_FLOAT16.
aclDataType dataType = aclDataType::ACL_DT_UNDEFINED;
ret = aclGetDataType(xTensor, &dataType);
// Obtain the stride information of xTensor. stridesValue is {4, 1} and stridesNum is 2.
int64_t *stridesValue = nullptr;
uint64_t stridesNum = 0;
ret = aclGetViewStrides(xTensor, &stridesValue, &stridesNum);
// Obtain the offset of the first element of xTensor relative to the storage. offset is 0.
int64_t offset = 0;
ret = aclGetViewOffset(xTensor, &offset);
// Obtain the data layout format of xTensor, which is ACL_FORMAT_ND.
aclFormat format = aclFormat::ACL_FORMAT_UNDEFINED;
ret = aclGetFormat(xTensor, &format);
// Obtain the actual physical layout shape of xTensor. storageDims is {2, 4} and storageDimsNum is 2.
int64_t *storageDims = nullptr;
uint64_t storageDimsNum = 0;
ret = aclGetStorageShape(xTensor, &storageDims, &storageDimsNum);
// Device-side address. Replace it with a valid device memory address (32-byte aligned).
void *deviceAddr = nullptr;

// 3. Create a tensor based on the attributes of xTensor.
aclTensor *yTensor = aclCreateTensor(viewDims, viewDimsNum, dataType, stridesValue, offset, format, storageDims, storageDimsNum, deviceAddr);

// 4. Destroy the aclTensor objects and free the memory manually.
ret = aclDestroyTensor(yTensor);
ret = aclDestroyTensor(xTensor);
delete[] viewDims;
delete[] stridesValue;
delete[] storageDims;
```
