# Transpose

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:36:30.621Z pushedAt=2026-12-01T08:17:17.400Z nl=2 -->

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
- Atlas 200I/500 A2 inference products: Not supported
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas inference products: Supported
<!-- end id5 -->
<!-- npu="910" id6 -->
- Atlas training products: Supported
<!-- end id6 -->

## Function

This function does not change the values of the tensor data. Instead, it performs transposition on the tensor.

The Transpose operator changes the arrangement order of a tensor across different dimensions to reorder its dimensions.

Specifically, it transposes the shape of the input tensor x according to the dimension order specified by perm and outputs the result.

## Prototype

- Input and output use different addresses.

    ```cpp
    const aclTensor *Transpose(const aclTensor *x, const aclTensor *y, const aclTensor *perm, aclOpExecutor *executor)
    ```

- Input and output use the same address.

    ```cpp
    const aclTensor *Transpose(const aclTensor *x, const aclIntArray *perm, aclOpExecutor *executor)
    ```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| x | Input/Output | Original input tensor. The input tensor x must be contiguous memory data. Supported data types: FLOAT16, FLOAT, INT8, INT16, INT32, INT64, UINT8, UINT16, UINT32, UINT64, BOOL, BFLOAT16. Supported data format: ND. |
| y | Output | Output tensor after transposition. The data type and data format are the same as x. |
| perm | Input | Integer array that represents the dimensions of the input tensor x. Supports aclIntArray\* and aclTensor\* types. Supports up to 8-dimensional transposition. The value must be within the range [0, Number of dimensions of x – 1]. Supported data types: INT32, INT64. Supported data format: ND. |
| executor | Input | Op executor that contains the operator computation flow. |

<!-- npu="A3,910b" id7 -->
> **Note**: BFLOAT16 applies only to the following products:
>
> - Atlas A2 products
> - Atlas A3 products
<!-- end id7 -->

## Return Values

If the transposition succeeds, the transposed tensor is returned. If it fails, nullptr is returned.

## Constraints

- Supports up to 8-dimensional transposition. That is, the dim of input x and perm is at most 8.
- The dimensions of input x and perm must be consistent.

## Examples

```cpp
// Create OpExecutor and check parameters using the boilerplate.
auto uniqueExecutor = CREATE_EXECUTOR();
CHECK_RET(uniqueExecutor.get() != nullptr, ACLNN_ERR_INNER_CREATE_EXECUTOR);

// Convert the input self into a contiguous tensor using the boilerplate.
auto selfContiguous = l0op::Contiguous(self, uniqueExecutor.get());
CHECK_RET(selfContiguous != nullptr, ACLNN_ERR_INNER_NULLPTR);

int64_t dims = selfContiguous->GetViewShape().GetDimNum();
int64_t valuePerm[dims] = {0, 2, 1, 3}; // Transpose the middle two dimensions of the original 4 dimensions, that is, swap axis 1 and axis 2.

auto perm = executor->AllocIntArray(valuePerm, dims);
selfContiguous = l0op::Transpose(selfContiguous, perm, uniqueExecutor.get());
```
