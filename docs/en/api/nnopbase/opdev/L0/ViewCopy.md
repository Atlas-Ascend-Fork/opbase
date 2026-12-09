# ViewCopy

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:36:35.104Z pushedAt=2026-12-01T08:17:17.404Z nl=2 -->

## Applicable Products

<!-- npu="950" id1 -->
- Ascend 950PR&950DT products: Not supported
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3 products: Supported
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2 products: Supported
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2 inference products: Supported
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas inference products: Supported
<!-- end id5 -->
<!-- npu="910" id6 -->
- Atlas training products: Supported
<!-- end id6 -->

## Function

This function is a common L0 API that moves a contiguous tensor to a contiguous or non-contiguous tensor.

The output tensor of an L2 API may be non-contiguous. Use this API to move a contiguous tensor to a non-contiguous tensor.

The output tensor can be contiguous or non-contiguous. The API handles both cases internally. The input must be contiguous.

Some aclnn APIs use an in-place implementation, where the output and input point to the same memory. When x and y of ViewCopy form an in-place relationship (see [Constraints](#constraints) for the condition), the 3-parameter prototype disables the aclnn operator cache. Use the 4-parameter prototype and set `inplaceFlag` to `true` to not disable the aclnn operator cache.

## Prototype

```cpp
const aclTensor *ViewCopy(const aclTensor *x, const aclTensor *y, aclOpExecutor *executor)
```

```cpp
const aclTensor *ViewCopy(const aclTensor *x, const aclTensor *y, aclOpExecutor *executor, bool inplaceFlag)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| x | Input | Input tensor. The data type and data format are not limited. The input must be contiguous memory data. |
| y | Output | Output tensor. The data type and data format are not limited. The data type, ViewShape, and data format must be consistent with x. |
| executor | Input | Op executor that contains the operator computation flow. |
| inplaceFlag | Input | In-place use case flag. Supported only by the 4-parameter prototype. Set to `true` when the caller can determine that x and y form an in-place relationship. Otherwise, set to `false`. For details, see [Constraints](#constraints). |

## Return Values

If the conversion succeeds, the output tensor is returned. If the conversion fails, nullptr is returned.

## Constraints

The input tensor must be contiguous.

The data type, data format, and ViewShape of x and y must be consistent. y must not come from workspace. Otherwise, the API returns nullptr.

x and y form an in-place relationship when all of the following conditions are met: x and y are both contiguous tensors, neither is workspace data allocated by the executor (that is, the data of both comes from tensors passed to the aclnn API), and `x->GetData()` equals `y->GetData()` (that is, both point to the same storage address of tensor data). When the caller can determine that x and y form an in-place relationship, set `inplaceFlag` to `true`. Otherwise, set it to `false` (or use the 3-parameter prototype). The API identifies and processes this parameter using the following logic:

- **Identification**: The API identifies `inplaceFlag` only when x and y form an in-place relationship. In other cases, this parameter is not identified.
- **Processing**: After identifying this parameter, the API determines whether to disable the aclnn operator cache based on its value:
  - `inplaceFlag` is `false` (or unspecified): Disables the aclnn operator cache. The cache key does not include the storage address of tensor data, so it cannot distinguish between "x and y at the same address" and "x and y at different addresses". The execution logic of the aclnn operator differs between these two cases. Reusing a cache generated for the different-address case when the addresses are the same does not match expectations.
  - `inplaceFlag` is `true`: Does not disable the aclnn operator cache. The caller has determined that x and y form an in-place relationship, so there is no mixed use of same-address and different-address cases. The cache key no longer has the ambiguity described above. This avoids unnecessary cache invalidation in the in-place use cases.

## Examples

```cpp
// Create an OpExecutor using the boilerplate.
auto uniqueExecutor = CREATE_EXECUTOR();

// If the output parameter out is a non-contiguous tensor, convert the computed contiguous tensor to non-contiguous.
auto viewCopyResult = l0op::ViewCopy(absResult, out, uniqueExecutor.get());

// In-place use case: x and y point to the same memory. Set inplaceFlag to true.
auto viewCopyInplaceResult = l0op::ViewCopy(selfRef, selfRef, uniqueExecutor.get(), true);
```
