# aicpu\_task

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:24:16.679Z pushedAt=2026-12-01T08:17:17.131Z nl=2 -->

The APIs described in this section are reserved and may be changed or deprecated in the future. Therefore, you are not advised to pay attention to or use these APIs.

**Table 1** API list

| API Definition | Function |
| --- | --- |
| bool RegisterAicpuWorkspaceTilingByName(const char* opName, AicpuWorkspaceTilingFunc tiling) | Registers the workspace size calculation callback by operator type name. This API is in the op::internal namespace and is the underlying registration entry of [REGISTER_AICPU_WORKSPACE_TILING](../common_macros_and_classes/REGISTER_AICPU_WORKSPACE_TILING.md). Operator developers register through that macro. `opName` must be a non-empty string and must match the operator type name used when creating the AI CPU execution task. `tiling` must be a non-null AicpuWorkspaceTilingFunc callback.<br>Returns `true` on success. For duplicate registration with the same name, the first callback is retained and `true` is returned. Returns `false` when the parameters are invalid or a memory allocation failure is caught. This API does not execute the callback or allocate device memory. Registration must be completed before the first execution task of the operator is created. |
| PrintAicpuAllTimeStampInfo(const char *opType) | Prints the system timestamp when an AI CPU task is executed. |
| AppendTensor(aclOpExecutor *executor, const aclTensor*arg, V &l) | Inserts an `aclTensor` pointer into a container. This is a template function. |
| AppendTensor(aclOpExecutor *executor, const aclScalar*arg, V &l) | Inserts an `aclScalar` pointer into a container. This is a template function. |
| AppendTensor(aclOpExecutor *executor, const aclIntArray*arg, V &l) | Inserts an `aclIntArray` pointer into a container. This is a template function. |
| AppendTensor(aclOpExecutor *executor, const aclTensorList*arg, V &l) | Inserts an `aclTensorList` pointer into a container. This is a template function. |
| CreateTensorListImpl(aclOpExecutor *executor, OpArg &arg, TensorList &l) | Creates a tensor list from input args. This is a template function. |
| CreateTensorList(aclOpExecutor *executor, OpArgList &t, TensorList &l) | Creates a tensor list. |
| Append1Byte(uint8_t *buf, uint8_t src) | Appends one byte to the specified buffer and returns the next write position. |
| AppendAttrForKey(const V &value, uint8_t *&key, size_t &keyLen) | Appends attribute information to the task key field. This is a template function. |
| AppendAttrForKey(const std::string &value, uint8_t *&key, size_t &keyLen) | Appends `const string &` attribute information to the task key field. |
| AppendAttrForKey(const std::string \*value, uint8_t \*&key, size_t &keyLen) | Appends `const string` pointer attribute information to the task key field. |
| AppendAttrForKey(std::string \*value, uint8_t \*&key, size_t &keyLen) | Appends `string` pointer attribute information to the task key field. |
| AppendAttrForKey(const std::vector\<V\> &value, uint8_t *&key, size_t &keyLen) | Appends `vector` attribute information to the task key field. |
| AppendAttrForKey(const aclIntArray \*value, uint8_t \*&key, size_t &keyLen) | Appends `const aclIntArray` attribute information to the task key field. |
| AppendAttrForKey(aclIntArray \*value, uint8_t \*&key, size_t &keyLen) | Appends `aclIntArray` attribute information to the task key field. |
| AppendAttrForKey(const aclFloatArray \*value, uint8_t \*&key, size_t &keyLen) | Appends `const aclFloatArray` attribute information to the task key field. |
| AppendAttrForKey(aclFloatArray \*value, uint8_t \*&key, size_t &keyLen) | Appends `aclFloatArray` attribute information to the task key field. |
| AppendAttrForKey(const aclBoolArray \*value, uint8_t \*&key, size_t &keyLen) | Appends `const aclBoolArray` attribute information to the task key field. |
| AppendAttrForKey(aclBoolArray \*value, uint8_t \*&key, size_t &keyLen) | Appends `aclBoolArray` attribute information to the task key field. |
| AddAicpuAttr(const aclIntArray *value, const std::string &attrName, AicpuAttrs &attrs) | Adds an AI CPU attribute field. |
| AddAicpuAttr(aclIntArray *value, const std::string &attrName, AicpuAttrs &attrs) | Adds an AI CPU attribute field. |
| AddAicpuAttr(const aclFloatArray *value, const std::string &attrName, AicpuAttrs &attrs) | Adds an AI CPU attribute field. |
| AddAicpuAttr(aclFloatArray *value, const std::string &attrName, AicpuAttrs &attrs) | Adds an AI CPU attribute field. |
| AddAicpuAttr(const aclBoolArray *value, const std::string &attrName, AicpuAttrs &attrs) | Adds an AI CPU attribute field. |
| AddAicpuAttr(aclBoolArray *value, const std::string &attrName, AicpuAttrs &attrs) | Adds an AI CPU attribute field. |
| AddAicpuAttr(const V &value, const std::string &attrName, AicpuAttrs &attrs) | Adds a simple data type attribute into the AI CPU attribute map. |
| GetTid() | Obtains the ID of the current working thread. |
| aclnnAicpuFinalize() | Deinitializes the AI CPU module. |
| CreateAicpuKernelLauncher(uint32_t opType, op::internal::AicpuTaskSpace &space, aclOpExecutor *executor, const FVector\<std::string\> &attrNames, op::OpArgContext*args) | Creates an AI CPU task delivery object. |
| AicpuTask() | Constructs a default instance of the `AicpuTask` class. |
| AicpuTask(const std::string &opType, const ge::UnknowShapeOpType unknownType) | Constructor of the AicpuTask class (with parameters). |
| AicpuTfTask(const std::string &opType, const ge::UnknowShapeOpType unknownType) | Constructor of the AI CPU TensorFlow operator framework task. |
| aclnnStatus Init(const FVector<const aclTensor *> &inputs, const FVector<aclTensor*> &outputs, const AicpuAttrs &attrs) | Initializes an operator framework task. |
| aclnnStatus InitImpl(const FVector\<const aclTensor*\>& inputs, const FVector\<aclTensor*\>& outputs, const AicpuAttrs& attrs, bool hasWorkspaceInfo) | Initialization method of AicpuCCTask. When AicpuCCTask::Init calls this method, hasWorkspaceInfo is false. When hasWorkspaceInfo is true, a workspace extension record is added. When it is false, the original record layout is retained.<br>Returns ACLNN_SUCCESS on success and an error code on failure. This method does not execute the tiling callback or allocate workspace. |
| aclnnStatus Run(aclOpExecutor *executor, aclrtStream stream) | Runs an operator framework task. |
| AicpuCCTask(const std::string &opType, const ge::UnknowShapeOpType unknownType) | Constructs a CANN operator task for the AI CPU framework. |
| aclnnStatus SetIoTensors(aclOpExecutor *executor, op::OpArgContext*args) | Refreshes the input and output addresses of a task. |
| void SetSpace(void *space) | Sets the container where a task is located. |
| void SetVisit(bool visit) | Sets whether a task is occupied. |
| AicpuTaskSpace(const std::string &opType,  const ge::UnknowShapeOpType unknownType = ge::DEPEND_IN_SHAPE,  const bool isTf = false) | Constructs an AI CPU task container. |
| AicpuTask \*FindTask(aclOpExecutor \*executor, op::OpArgContext \*args, const FVector<const aclTensor*> &inputs) | Checks if a task can be reused. |
| AicpuTask \*FindTaskImpl(aclOpExecutor \*executor, op::OpArgContext \*args, const FVector\<const aclTensor*\>& inputs, bool hasWorkspaceInfo) | Method of AicpuTaskSpace. Finds a reusable task whose key matches and that is not occupied. hasWorkspaceInfo indicates whether a workspace extension record is included and must be consistent with the value used at creation.<br>On a hit, marks the task as occupied and returns it. On a miss, returns nullptr. |
| AicpuTask \*GetOrCreateTask(aclOpExecutor \*executor, const FVector\<std::string\> &attrNames, op::OpArgContext \*args) | Obtains a new or reused task. |
| AicpuTask \*GetOrCreateTaskImpl(aclOpExecutor \*executor, const FVector\<std::string\>& attrNames, op::OpArgContext \*args, bool hasWorkspaceInfo) | Method of AicpuTaskSpace. Obtains a reusable task or creates a task. When hasWorkspaceInfo is true, it is used for CANN operator tasks with workspace extension records. The caller must provide the corresponding workspace parameters in args.<br>Returns the task on success and nullptr on failure. A record is reserved at creation. SetIoTensors updates the address and original byte count before execution. |
| void SetRef(const size_t index, const bool isInput = true) | Sets the specified index as a reference-type input. |
| bool IsRef(const size_t index, const bool isInput = true) const | Checks if the specified index is a reference-type input. |
| uint64_t CalcHostInputDataSize(const FVector<const aclTensor *> &inputs, size_t alignBytes) const | Calculates the total size of input data stored on the host side. |
| uint64_t CalcDeviceCacheSize(const FVector<const aclTensor *> &inputs, std::unique_ptr\<AicpuTask\> &aicpuTask) const | Calculates the size of the memory reserved on the device side. |
| void Clear() | Clears cached tasks. |
| static size_t GenHashBinary(const uint8_t *addr, uint32_t len) | Generates the hash key seed for a task. |
| size_t GenTaskKey(uint8_t inputKey[], size_t &keyLen, op::OpArgContext *args, const FVector<const aclTensor*> &inputs) const | Generates a key for task search. |

## Parameters

The following parameters correspond to the API list above. "Required" means that the parameter must be explicitly provided when the API is called. Whether a pointer can be null is determined by the constraints of the specific parameter. Length, capacity, and offset are in bytes, and indexes start from 0.

### Callback Registration and Timestamp Printing Parameters

| Parameter | Type | Required | Value Range | Default Value | Description and Constraints |
| --- | --- | --- | --- | --- | --- |
| `opName` | `const char *` | Required | A non-null pointer to a non-empty null-terminated string | None | Operator type name. Must match the name used when creating the task. Registration must be completed before the first task is created. |
| `tiling` | `AicpuWorkspaceTilingFunc` | Required | A non-null callback function pointer | None | Callback for calculating the workspace size. The validity period of the dynamic library where the callback resides must cover the callback usage period. The callback outputs the raw byte count through `uint64_t &workspaceSize`, where 0 indicates no requirement. The callback returns `aclnnStatus`. |
| `opType` | `const char *` | Required | A valid null-terminated operator name string | None | Print tag used by `PrintAicpuAllTimeStampInfo`. |

### Tensor List Construction Parameters

`AppendTensor`, `CreateTensorListImpl`, and `CreateTensorList` append results to the container without clearing the existing content first.

| Parameter | Type | Required | Value Range | Default Value | Description and Constraints |
| --- | --- | --- | --- | --- | --- |
| `executor` | `aclOpExecutor *` | Required | Must be a valid non-null executor for Scalar and IntArray conversion | None | Used to convert scalars or integer arrays into host tensors. Overloads that directly append tensors or expand a TensorList do not use this parameter. |
| `arg` | `const aclTensor *` | Required | A valid tensor pointer or `nullptr` | None | Directly appends the tensor pointer to the container. An empty input slot can be retained. |
| `arg` | `const aclScalar *` | Required | A valid non-null scalar pointer | None | Converts to a host tensor by the scalar data type through the executor, and then appends the conversion result. |
| `arg` | `const aclIntArray *` | Required | A valid non-null integer array pointer | None | Converts to a `DT_INT64` host tensor through the executor, and then appends the conversion result. |
| `arg` | `const aclTensorList *` | Required | A valid non-null list pointer | None | Expands and appends the tensor pointers in the list in order. |
| `arg` | `OpArg &` | Required | A parameter of type `OPARG_ACLTENSOR`, `OPARG_ACLSCALAR`, `OPARG_INT_LIST`, or `OPARG_ACLTENSOR_LIST` | None | Single input parameter of `CreateTensorListImpl`. The content must meet the requirements of the corresponding `AppendTensor` overload. For other types, an error is recorded and the current dispatch ends. |
| `t` | `OpArgList &` | Required | A valid parameter list, which can be empty | None | Parameter list traversed by `CreateTensorList`. Each item must meet the conversion requirements of the corresponding type. |
| `l` | `V &` | Required | A container that supports the `emplace_back` operation of tensor pointers | None | Input/output container of `AppendTensor`, which receives the appended results. |
| `l` | `TensorList &` | Required | A container that supports appending tensor pointers | None | Input/output container of `CreateTensorListImpl` and `CreateTensorList`, which receives the expanded results. |

### Attribute and Key Data Appending Parameters

`Append1Byte` writes one byte. `AppendAttrForKey` encodes task key attributes. `AddAicpuAttr` writes to the attribute map.

| Parameter | Type | Required | Value Range | Default Value | Description and Constraints |
| --- | --- | --- | --- | --- | --- |
| `buf` | `uint8_t *` | Required | A valid address with at least one writable byte | None | Write position of a single byte. The caller must ensure that the buffer capacity is valid. The next write position is obtained through the return value after writing. |
| `src` | `uint8_t` | Required | 0 to 255 | None | Single byte value to append. |
| `value` | `const V &`, `const std::string &`, `const std::string *`, `std::string *`, `const std::vector<V> &`, `const aclIntArray *`, `aclIntArray *`, `const aclFloatArray *`, `aclFloatArray *`, `const aclBoolArray *`, `aclBoolArray *` | Required | An attribute value that matches the corresponding overload type. Pointer forms must be non-null. | None | Input attribute value of `AppendAttrForKey`. Generic objects are appended by byte representation, and strings and lists are appended by element. |
| `key` | `uint8_t *&` | Required | Points to the current writable position of the valid key buffer | None | Input/output parameter. Moves backward after appending. Must correspond to the cumulative length `keyLen`. |
| `keyLen` | `size_t &` | Required | Initial value is 0 to `kAicpuKeyBufLen` | None | Input/output cumulative byte count. The basic append logic stops when the current 1024-byte capacity is reached and does not return a truncation error. The caller must control the encoding length. |
| `value` | `const V &`, `const aclIntArray *`, `aclIntArray *`, `const aclFloatArray *`, `aclFloatArray *`, `const aclBoolArray *`, `aclBoolArray *` | Required | An attribute value that matches the corresponding overload type. Array pointers must be non-null. | None | Input attribute value of `AddAicpuAttr`. Arrays are converted to the corresponding vector and then written to the attribute map. |
| `attrName` | `const std::string &` | Required | An attribute name that matches the target operator definition | None | Name used when writing to `attrs`. |
| `attrs` | `AicpuAttrs &` | Required | A valid attribute map, which can be empty | None | Input/output parameter that stores the mapping from name to attribute value. Duplicate names overwrite the original value. |

### Task Class Construction and Common Method Parameters

For the three task class constructors, `opType` and `unknownType` must be explicitly provided. The first three parameters of `InitImpl` have the same meaning as those of `Init`.

| Parameter | Type | Required | Value Range | Default Value | Description and Constraints |
| --- | --- | --- | --- | --- | --- |
| `opType` | `const std::string &` | Required | A type name consistent with the target operator | None | Task construction parameter, used for parameter generation, logging, and operator loading. |
| `unknownType` | `const ge::UnknowShapeOpType` | Required | A valid enumeration value defined in the accompanying `graph/types.h` | None | Dynamic shape handling category of the operator. |
| `inputs` | `const FVector<const aclTensor *> &` | Required | An input tensor list that matches the operator definition | None | Input task parameter description. The order must be consistent with the binding before execution. Empty input slots can be retained according to the operator definition. |
| `outputs` | `const FVector<aclTensor *> &` | Required | An output tensor list whose elements are valid and match the operator definition | None | Output task parameter description. The order must be consistent with the binding before execution. |
| `attrs` | `const AicpuAttrs &` | Required | An attribute map that matches the operator definition, which can be empty | None | Operator attributes required for initialization. |
| `hasWorkspaceInfo` | `bool` | Required | `true` or `false` | None | Whether `InitImpl` reserves a workspace extension record. `Init` passes `false` when calling this method. The actual address and raw byte count are refreshed before execution. |
| `executor` | `aclOpExecutor *` | Required | A valid non-null executor pointer | None | Executor used by `Run` and `SetIoTensors`. A valid workspace address and execution stream must be provided during execution. |
| `stream` | `aclrtStream` | Required | The runtime stream used for this execution | None | Execution stream of `Run`. Must be consistent with the stream of the executor. Initialization and `SetIoTensors` refresh must be completed before calling. |
| `args` | `op::OpArgContext *` | Required | A valid non-null argument context pointer | None | `SetIoTensors` expands inputs and outputs from it and refreshes workspace records as needed. This method borrows the object and does not take ownership. |
| `space` | `void *` | Required | A valid address of the owning `AicpuTaskSpace` | None | Task space bound by `SetSpace`. Its validity period must cover the task usage period. |
| `visit` | `bool` | Required | `true` or `false` | None | Occupied flag of `SetVisit`. `true` means occupied, and `false` means released. |

### Task Space Parameters

| Parameter | Type | Required | Value Range | Default Value | Description and Constraints |
| --- | --- | --- | --- | --- | --- |
| `opType` | `const std::string &` | Required | A type name consistent with the target operator | None | Operator type managed by this task space. |
| `unknownType` | `const ge::UnknowShapeOpType` | Optional | A valid enumeration value defined in the accompanying `graph/types.h` | `ge::DEPEND_IN_SHAPE` | Dynamic shape handling category. |
| `isTf` | `const bool` | Optional | `true` or `false` | `false` | `true` uses the TensorFlow path, and `false` uses the CANN path. |
| `executor` | `aclOpExecutor *` | Required | A valid non-null executor pointer | None | Used for task lookup and creation, and updates the device-side AI CPU memory budget as needed. |
| `args` | `op::OpArgContext *` | Required | A valid non-null argument context pointer | None | Input, output, and attribute context required for lookup and creation. The caller retains ownership. |
| `inputs` | `const FVector<const aclTensor *> &` | Required | A valid input list that can contain empty input slots | None | During lookup, the data type and view format participate in key generation. During capacity statistics, only host inputs are accumulated, and null pointers and non-host inputs are skipped. |
| `attrNames` | `const FVector<std::string> &` | Required | A name list that corresponds one-to-one with the attribute list | None | The quantity and order must be consistent with the attribute list in `args`. An empty container is used when there are no attributes. |
| `hasWorkspaceInfo` | `bool` | Required | `true` or `false` | None | Extension layout flag used by `FindTaskImpl` and `GetOrCreateTaskImpl`. Lookup must be consistent with creation. When the CANN path is `true`, the corresponding workspace parameters must be provided. |
| `index` | `const size_t` | Required | A valid index of the corresponding input or output list, starting from 0 | None | Reference index. The caller must ensure that the upper bound is valid. The reference flag should be set before the first task is created. |
| `isInput` | `const bool` | Optional | `true` or `false` | `true` | `true` selects the input, and `false` selects the output. |
| `alignBytes` | `size_t` | Required | A value greater than 0 for valid capacity calculation. Actual task paths use 4 or 64. | None | Alignment granularity of host inputs, in bytes. When 0 is passed, the current implementation counts the value as 0. |
| `aicpuTask` | `std::unique_ptr<AicpuTask> &` | Required | A smart pointer reference that holds a valid and initialized task | None | Used to read the device extension information length and alignment granularity. Does not transfer task ownership. |

### Task Key Helper Method Parameters

`GenHashBinary` and `GenTaskKey` are private helper methods of `AicpuTaskSpace`.

| Parameter | Type | Required | Value Range | Default Value | Description and Constraints |
| --- | --- | --- | --- | --- | --- |
| `addr` | `const uint8_t *` | Required | A valid address with at least `len` readable bytes | None | Data to be hashed by `GenHashBinary`. |
| `len` | `uint32_t` | Required | Byte length of the valid data | None | The caller must ensure that the length does not exceed the readable buffer. |
| `inputKey` | `uint8_t[]` | Required | A writable buffer of at least 1024 bytes | None | Output key buffer of `GenTaskKey`. The caller must ensure that the total amount of input and attribute encoding does not exceed the capacity. |
| `keyLen` | `size_t &` | Required | Number of valid key bytes output | None | Output parameter that returns the key length. The function itself returns the hash value. |
| `args` | `op::OpArgContext *` | Required | A valid non-null argument context pointer | None | The attributes in it participate in key generation. This method borrows the context. |
| `inputs` | `const FVector<const aclTensor *> &` | Required | A valid input list that can contain empty input slots | None | The data type and view format participate in key generation. Empty input slots are skipped. |

### Launcher Creation Parameters

`CreatAicpuKernelLauncher` receives the following parameters. The names are consistent with the current source code.

| Parameter | Type | Required | Value Range | Default Value | Description and Constraints |
| --- | --- | --- | --- | --- | --- |
| `opType` | `uint32_t` | Required | A registered operator type ID that satisfies `0 < opType < MAX_OP_TYPE_COUNT` | None | The current upper bound is 1024. Must correspond to the operator type of the task space. |
| `space` | `op::internal::AicpuTaskSpace &` | Required | A valid task space reference | None | Used for task lookup, creation, and reuse. Its validity period must cover the task and launcher usage period. |
| `executor` | `aclOpExecutor *` | Required | A valid non-null executor pointer | None | Used for workspace planning and launcher registration. |
| `attrNames` | `const FVector<std::string> &` | Required | A name list consistent in quantity and order with the attribute list of `args` | None | An empty container is used when there are no attributes. |
| `args` | `op::OpArgContext *` | Required | A valid non-null argument context created by the framework | None | Input whose ownership is transferred. After the call, it is released by this function or the launcher. The caller must not release it again. |

`GetTid()`, `aclnnAicpuFinalize()`, and `Clear()` have no parameters. For the calling conventions of the task class, see [AicpuTask Class](AicpuTaskClass.md). For task space constraints, see [AicpuTaskSpace Class](AicpuTaskSpaceClass.md).

## Examples

The following snippet assumes that the operator has been registered, the task space, executor, and argument context are all valid, and the attribute list is empty. It shows the launcher creation call. A complete device execution also requires preparing the runtime environment, inputs, outputs, and workspace.

```cpp
#include "opdev/aicpu/aicpu_task.h"

aclnnStatus EnqueueAicpuTask(
    uint32_t opType, op::internal::AicpuTaskSpace &space,
    aclOpExecutor *executor, op::OpArgContext *args)
{
    const op::FVector<std::string> attrNames{};
    // Ownership of args is transferred to the creation function. The caller does not release it after the call.
    return op::internal::CreatAicpuKernelLauncher(
        opType, space, executor, attrNames, args);
}
```
