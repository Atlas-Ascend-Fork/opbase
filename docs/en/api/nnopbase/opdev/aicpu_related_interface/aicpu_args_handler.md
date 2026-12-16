# aicpu\_args\_handler

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:23:40.209Z pushedAt=2026-12-01T08:17:17.119Z nl=2 -->

The APIs described in this section are reserved and may be changed or deprecated in the future. Therefore, you are not advised to pay attention to or use these APIs.

**Table 1** API list

| API Definition | Function |
| --- | --- |
| AicpuArgsHandler(const std::string &opType, const std::string &nodeName, const uint32_t ioNum, const bool needDeviceExt) | Indicates the auxiliary class used by the AI CPU framework to construct AI CPU opTask. |
| opType_(opType) | Operator name. |
| nodeName_(nodeName) | Indicates the node name, which is the same as the operator name. This is a reserved parameter. |
| ioNum_(ioNum) | Indicates the total number of inputs and outputs of an operator. |
| needDeviceExt_(needDeviceExt) | Indicates whether additional device memory needs to be allocated. |
| args_({}) | Object of the parameters for interacting with Runtime. Used to deliver computing tasks. |
| GetIoAddr() | Obtains the pointer to memory for storing the input/output address in the args memory. |
| get() | Obtains the start address of memory managed by the smart pointer. |
| GetExtInfoAddr() | Obtains the pointer to memory for storing extended parameters in args. |
| GetArgs() | Obtains the pointer to the args memory. |
| GetArgsEx() | Obtains the pointer to the object for interacting with Runtime. |
| GetNodeName() | Obtains the node name, which is the same as the operator name. |
| GetIoNum() | Obtains the total number of inputs and outputs of an operator. |
| GetHostInputSize() | Obtains the input size of host memory. |
| GetInputAddrAlignBytes() | Obtains the byte alignment of specified address allocation. |
| SetSpace(void *space) | Sets the operator space to which the args handler belongs. |
| MallocMem() | Allocates memory for args. |
| ResetHostInputInfo() | Resets the input information on the host. |
| AddHostInput(const size_t idx, void *data, const size_t srcSize, const size_t alignSize) | Records the input information on the host. |
| UpdateIoAddr(const FVector<const aclTensor *> &inputs, const FVector<aclTensor*> &outputs, const aclrtStream stream, aclOpExecutor *executor, const uint64_t deviceExtMemSize, const uint64_t deviceCacheOffset) | Updates the input and output addresses in args. |
| AicpuArgsHandler() | Indicates the auxiliary class used by the AI CPU framework to construct AI CPU opTask. |
| UpdateDeviceExtInfoAddr(void *deviceExtInfoAddr) | Updates the address for storing extended parameters on the device. |
| SetLaunchArgs(const size_t argSize) | Sets the sizes of parameters in args. |
| GetDeviceCacheAddr(void *&deviceAddr, aclOpExecutor*executor, const uint64_t deviceCacheOffset) | Obtains the address of reserved memory on the device. |
| AicpuCCArgsHandler(const std::string &opType, const std::string &nodeName, const uint32_t ioNum, const bool needDeviceExt) | Indicates the class for managing AI CPU CANN operator framework parameters. |
| GenCCArgs(const FVector<const aclTensor *> &inputs, const FVector<aclTensor*> &outputs, const AicpuAttrs &attrs, std::string &taskInfo) | Generates the AicpuParamHead, IO addresses, and nodedef information in the CANN operator args. |
| BuildCCArgs(const std::string &argData, const std::string &kernelName, const std::string &soName, const size_t extInfoSize) | Encapsulates parameters in args of the CANN operator. |
| SetHostArgs(const std::string &argData, const size_t extInfoSize) | Sets the address and length of memory in args. |
| SetOffsetArgs() | Sets the offset value in args. |
| AicpuTfArgsHandler(const std::string &opType, const std::string &nodeName, const uint32_t ioNum, const bool needDeviceExt) | Class for managing AI CPU TensorFlow operator framework parameters. |
| GenTfArgs(const FVector<const aclTensor *> &inputs, const FVector<aclTensor*> &outputs, const AicpuAttrs &attrs, STR_FWK_OP_KERNEL &fwkOpKernel, std::string &taskInfo) | Generates the KernelRunParam and nodedef information in the TensorFlow operator args, and fills STR_FWK_OP_KERNEL. |
| BuildTfArgs(STR_FWK_OP_KERNEL &fwkOpKernel, const std::string &taskInfo, const size_t extInfoSize) | Encapsulates parameters in args of the TensorFlow operator. |
| GenNodeDef(const FVector<const aclTensor *> &inputs, const AicpuAttrs &attrs, ge::Buffer &nodeDefBytes) | Generates the operator descriptor information, including input and output shapes and attributes. |
| UpdateKernelId() | Updates the Kernel field in args to match the kernel cache on the device. |

## Parameters

### Construction Parameters

The constructor parameters of the three classes have the same meaning. They are all input parameters, required, and have no default value.

| Name | Type | Required | Value Range | Unit | Constraints |
| --- | --- | --- | --- | --- | --- |
| `opType` | `const std::string &` | Required | A type name consistent with the target operator | None | Operator type name. The constructor itself does not check whether the string is empty. |
| `nodeName` | `const std::string &` | Required | Node name string | None | The current task initialization path passes the same value as `opType`. The constructor itself does not perform equality validation. |
| `ioNum` | `const uint32_t` | Required | 0 to UINT32_MAX | count | Total number of input and output address slots. Must be consistent with the subsequent input/output lists and serialized parameters. |
| `needDeviceExt` | `const bool` | Required | `true` or `false` | None | Whether to use independent device extension information memory. The current task path passes `true` when the dynamic shape handling category is `ge::DEPEND_SHAPE_RANGE`, and `false` otherwise. |

### Host Input Parameters

The parameters of `AddHostInput` are all input parameters, required, and have no default value.

| Name | Type | Required | Value Range | Unit | Constraints |
| --- | --- | --- | --- | --- | --- |
| `idx` | `const size_t` | Required | A valid index of the current input list, starting from 0 and less than `ioNum_` | None | Input address slot index. The caller must ensure that the index is valid. The method itself does not check the index range. |
| `data` | `void *` | Required | A valid source address when `srcSize > 0`; can be null when `srcSize == 0` | None | Source data address on the host. Must have at least `srcSize` readable bytes. Copy is skipped when the length is 0. |
| `srcSize` | `const size_t` | Required | 0 to `alignSize` | byte | Raw data length actually copied, which should be consistent with the source data. |
| `alignSize` | `const size_t` | Required | Not less than `srcSize`, and the cumulative aligned length does not exceed 1024 | byte | Data length rounded up by the alignment granularity. The current call path uses `RoundUp(srcSize, GetInputAddrAlignBytes())`. It is not the alignment granularity itself. |

Buffer allocation and offset setting must be completed before the call. The caller must ensure that the index, source data, and length relationships are valid. The cumulative aligned length must satisfy `hostInputSize_ + alignSize <= 1024`, in bytes. The alignment granularity is obtained by `GetInputAddrAlignBytes()`. The CANN path is initially 4 bytes, and it is 64 bytes after TensorFlow parameter construction.

### Address Update and Task Space Parameters

The following parameters must be explicitly provided and have no default value. Length and offset are in bytes.

| Name | Type | Required | Value Range | Unit | Constraints |
| --- | --- | --- | --- | --- | --- |
| `SetSpace.space` | `void *` | Required | A valid task space address | None | Address of the `AicpuTaskSpace` to which the input belongs. The validity period of the space should cover the task usage period. TensorFlow parameter generation reads the reference flag through this address. A valid space should be bound before generation. |
| `UpdateIoAddr.inputs` | `const FVector<const aclTensor *> &` | Required | A valid input list that can contain empty input slots | None | Input list for this execution, in the same order as at construction. A null input pointer is written as address 0. Host inputs take the copy or device cache path. |
| `UpdateIoAddr.outputs` | `const FVector<aclTensor *> &` | Required | An output list whose elements are valid and located at `kOnDeviceHbm` | None | Output list for this execution, in the same order as at construction. Non-device outputs return an internal error. |
| `UpdateIoAddr.stream` | `const aclrtStream` | Required | A valid runtime stream used for this execution | None | Execution stream used for asynchronous copy. Should be consistent with the stream of the executor and subsequent task delivery. |
| `UpdateIoAddr.executor` | `aclOpExecutor *` | Required | A valid non-null executor pointer | None | Used to obtain the workspace base address and device cache budget. |
| `UpdateIoAddr.deviceExtMemSize` | `const uint64_t` | Required | 0 to the device-side AI CPU memory budget of the executor | byte | Length of the reserved device extension information. |
| `UpdateIoAddr.deviceCacheOffset` | `const uint64_t` | Required | A valid offset within the device cache area reserved by the workspace | byte | Offset of the start position of the device-side host input cache relative to the workspace base address, determined by the extension information refresh process before execution. |
| `GetDeviceCacheAddr.deviceAddr` | `void *&` | Required | A valid device cache address written by the method | None | Output parameter. The caller receives the available device cache address for this execution by reference. |
| `GetDeviceCacheAddr.executor` | `aclOpExecutor *` | Required | A valid non-null executor pointer | None | The workspace has been allocated and the reserved area is large enough for the current data. |
| `GetDeviceCacheAddr.deviceCacheOffset` | `const uint64_t` | Required | A valid offset within the device cache area reserved by the workspace | byte | Workspace offset used when the device cache base address is first established. The returned address also adds the used `deviceCacheSize_`. |
| `UpdateDeviceExtInfoAddr.deviceExtInfoAddr` | `void *` | Required | A valid address when independent device extension information is required; can be null for other paths | None | Input device extension information address. Other paths use the runtime placeholder record. |

### Parameter Generation and Construction Parameters

The following parameters must be explicitly provided and have no default value.

| Name | Type | Required | Value Range | Unit | Constraints |
| --- | --- | --- | --- | --- | --- |
| `GenCCArgs/GenTfArgs.inputs` | `const FVector<const aclTensor *> &` | Required | An input tensor list consistent with the target operator definition | None | Used for parameter description generation. The order is consistent with subsequent execution. |
| `GenCCArgs/GenTfArgs.outputs` | `const FVector<aclTensor *> &` | Required | An output tensor list consistent with the target operator definition | None | Used for parameter description generation. The order is consistent with subsequent execution. |
| `GenCCArgs/GenTfArgs.attrs` | `const AicpuAttrs &` | Required | An attribute map that matches the operator definition, which can be empty | None | Input attribute map. An empty map is used when there are no attributes. |
| `GenCCArgs/GenTfArgs.taskInfo` | `std::string &` | Required | A string to which binary task parameters can be appended | None | Input/output parameter that appends the generated binary task parameters. The current construction path passes an empty string. The method does not clear the existing content first. |
| `GenTfArgs.fwkOpKernel` | `STR_FWK_OP_KERNEL &` | Required | A writable TensorFlow framework delivery structure | None | Input/output parameter that fills the framework delivery structure for subsequent use by `BuildTfArgs`. |
| `BuildCCArgs/SetHostArgs.argData` | `const std::string &` | Required | Binary parameters produced by the CANN generation path | None | Input parameter. The number of IOs in the parameter header should be consistent with `ioNum_`. |
| `BuildCCArgs.kernelName` | `const std::string &` | Required | Function name provided by the operator loading and registration process | None | Input kernel function name to be delivered. |
| `BuildCCArgs.soName` | `const std::string &` | Required | Shared library name provided by the operator loading process | None | Input shared library name. Special handling is retained for custom operator libraries. |
| `BuildCCArgs/SetHostArgs/BuildTfArgs.extInfoSize` | `const size_t` | Required | Serialization length of the actual extension information | byte | Input parameter. Must be consistent with the actual extension information length. |
| `BuildTfArgs.fwkOpKernel` | `STR_FWK_OP_KERNEL &` | Required | Framework delivery structure filled by `GenTfArgs` | None | Input/output parameter. Continues to update fields such as the extension length and kernel ID and copies them into the buffer. |
| `BuildTfArgs.taskInfo` | `const std::string &` | Required | Binary task parameters generated by `GenTfArgs` | None | Input task parameters required for constructing the TensorFlow parameter buffer. |
