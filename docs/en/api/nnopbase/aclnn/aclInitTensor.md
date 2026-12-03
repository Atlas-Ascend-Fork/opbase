# aclInitTensor

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:20:57.124Z pushedAt=2026-12-01T08:17:17.079Z nl=2 -->

## Function

Initializes the parameters of a given aclTensor created by the [aclCreateTensor](aclCreateTensor.md) call.

If you want to reuse an existing aclTensor, you can call this API to reset the aclTensor attributes.

## Prototype

```cpp
aclnnStatus aclInitTensor(aclTensor *tensor, const int64_t *viewDims, uint64_t viewDimsNum, aclDataType dataType, const int64_t *stride, int64_t offset, aclFormat format, const int64_t *storageDims, uint64_t storageDimsNum, void *tensorDataAddr)
```

## Parameters

> StorageShape and ViewShape of aclTensor:
>
> - ViewShape indicates the logical shape of the tensor, which is the size of the tensor required for actual use.
> - StorageShape indicates the actual physical layout shape of the tensor, which is the actual size of the tensor in memory.
> The following is an example:
> - If StorageShape is \[10, 20\], the tensor is arranged in the memory based on \[10, 20\].
> - If ViewShape is \[2, 5, 20\], the tensor can be considered as a data block \[2, 5, 20\] for operator use.

| Parameter | Input/Output | Description |
| --- | --- | --- |
| tensor | Input | aclTensor whose parameters are to be initialized. |
| viewDims | Input | ViewShape dimension value of a tensor, which is a non-negative integer. |
| viewDimsNum | Input | Number of ViewShape dimensions of a tensor. |
| dataType | Input | Data type of the tensor. |
| stride | Input | Access stride of elements in each dimension of the tensor, which is a non-negative integer. |
| offset | Input | Offset of the first element of the tensor relative to storage, which is a non-negative integer. |
| format | Input | Tensor format. |
| storageDims | Input | StorageShape dimension value of the tensor, which is a non-negative integer. |
| storageDimsNum | Input | Number of StorageShape dimensions of a tensor. |
| tensorDataAddr | Input | Storage address of the tensor on the device. The address must be 32-byte aligned. Otherwise, an undefined error may occur. |

## Return Values

0: success; others: failure. For the list of return codes, see [Common API Return Codes](public_interface_return_code.md).

## Constraints

- This API must be called before the first-phase API aclxxXxxGetWorkspaceSize is called or after the second-phase API aclxxXxx is called. It cannot be called between the first-phase and second-phase API calls.

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
std::vector<int64_t> viewDims = {2, 4};
std::vector<int64_t> stride = {4, 1};
std::vector<int64_t> storageDims = {2, 4};  
// tensor is the reused aclTensor that has been created.
// deviceAddr is the storage address of the tensor on the device.
auto ret = aclInitTensor(tensor, viewDims.data(), viewDims.size(), ACL_FLOAT16, stride.data(), 0, aclFormat::ACL_FORMAT_ND, storageDims.data(), storageDims.size(), deviceAddr);
```
