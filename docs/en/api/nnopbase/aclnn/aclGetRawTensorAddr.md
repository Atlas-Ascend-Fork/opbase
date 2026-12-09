# aclGetRawTensorAddr

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:20:02.905Z pushedAt=2026-12-01T08:17:17.056Z nl=2 -->

## Function

Obtains the device memory address recorded in the aclTensor created by calling the [aclCreateTensor](aclCreateTensor.md) API.

## Prototype

```cpp
aclnnStatus aclGetRawTensorAddr(const aclTensor *tensor, void **addr)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| tensor | Input | Pointer to the input aclTensor. |
| addr | Output | Device memory address recorded in the aclTensor. |

## Return Values

0: success; others: failure. For the return code list, see [Common API Return Codes](public_interface_return_code.md).

Possible causes:

- If error code 161001 is returned, `tensor` or `addr` is a null pointer.

## Constraints

- This API must be called before the first-phase API aclxxXxxGetWorkspaceSize is called or after the second-phase API aclxxXxx is called. It cannot be called between the first-phase and second-phase API calls.
- This API can be used together with [aclSetRawTensorAddr](aclSetRawTensorAddr.md) to check whether the updated result meets the expectation.

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Create the input and output tensors inputTensor and outputTensor.
std::vector<int64_t> shape = {1, 2, 3};
void *addr1;
void *addr2;
... // Allocate device memory addr1 and addr2.
aclTensor *inputTensor = aclCreateTensor(shape.data(), shape.size(), aclDataType::ACL_FLOAT, nullptr, 0, aclFormat::ACL_FORMAT_ND, shape.data(), shape.size(), addr1);
aclTensor *outputTensor = aclCreateTensor(shape.data(), shape.size(), aclDataType::ACL_FLOAT, nullptr, 0, aclFormat::ACL_FORMAT_ND, shape.data(), shape.size(), addr2);

void *getAddr1 = nullptr;
void *getAddr2 = nullptr;
// Obtain the device memory address recorded in inputTensor. The memory address pointed to by the pointer getAddr1 obtained here is consistent with addr1.
auto ret = aclGetRawTensorAddr(inputTensor, &getAddr1);
// Obtain the device memory address recorded in outputTensor. The memory address pointed to by the pointer getAddr2 obtained here is consistent with addr2.
ret = aclGetRawTensorAddr(outputTensor, &getAddr2);

// Call the first-phase and second-phase APIs of the Xxx operator.
ret = aclxxXxxGetWorkspaceSize(inputTensor, outputTensor, &workspaceSize, &executor);
ret = aclxxXxx(workspace, workspaceSize, executor, stream);
...
```
