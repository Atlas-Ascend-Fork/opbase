# aclSetRawTensorAddr

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:22:03.050Z pushedAt=2026-12-01T08:17:17.089Z nl=2 -->

## Function

Updates the device memory address recorded in the aclTensor created by calling the [aclCreateTensor](aclCreateTensor.md) API.

Generally, if the network needs to frequently reuse aclTensor (that is, the attributes such as shape and format remain the same), this API can be used to update the original device memory address of aclTensor.

## Prototype

```cpp
aclnnStatus aclSetRawTensorAddr(aclTensor *tensor, void *addr)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| tensor | Input | aclTensor pointer to be updated. |
| addr | Input | Device storage address to be updated to the specified aclTensor. The address must be 32-byte aligned. Otherwise, an undefined error may occur. |

## Return Values

0: success; others: failure. For the return code list, see [Common API Return Codes](public_interface_return_code.md).

Possible causes:

- If error code 161001 is returned, `tensor` is a null pointer.

## Constraints

- This API must be called before the first-phase API aclxxXxxGetWorkspaceSize is called or after the second-phase API aclxxXxx is called. It cannot be called between the first-phase and second-phase API calls.
- This API can be used together with [aclGetRawTensorAddr](aclGetRawTensorAddr.md) to check whether the updated result meets the expectation.

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
// Create the input and output tensors inputTensor and outputTensor.
std::vector<int64_t> shape = {1, 2, 3};
aclTensor *inputTensor = aclCreateTensor(shape.data(), shape.size(), aclDataType::ACL_FLOAT, nullptr, 0, aclFormat::ACL_FORMAT_ND, shape.data(), shape.size(), nullptr);
aclTensor *outputTensor = aclCreateTensor(shape.data(), shape.size(), aclDataType::ACL_FLOAT, nullptr, 0, aclFormat::ACL_FORMAT_ND, shape.data(), shape.size(), nullptr);
// Call the first-phase and second-phase APIs of the Xxx operator.
auto ret = aclxxXxxGetWorkspaceSize(inputTensor, outputTensor, &workspaceSize, &executor);
ret = aclxxXxx(workspace, workspaceSize, executor, stream);
...

void *addr1;
void *addr2;
... // Allocate device memory addr1 and addr2.
ret = aclSetRawTensorAddr(inputTensor, addr1); // Update the device address of the input tensor inputTensor.
ret = aclSetRawTensorAddr(outputTensor, addr2); // Refresh the device address of the output tensor outputTensor.
...
// After reusing inputTensor and outputTensor, call the first-phase and second-phase APIs of the Yyy operator.
auto ret = aclnnYyyGetWorkspaceSize(inputTensor, outputTensor, &workspaceSize, &executor);
ret = aclnnYyy(workspace, workspaceSize, executor, stream);
...
```
