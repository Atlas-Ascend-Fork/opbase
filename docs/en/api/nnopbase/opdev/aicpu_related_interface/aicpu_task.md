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
| AicpuTask(const std::string &opType, const ge::UnknowShapeOpType unknownType) | Constructs an AI CPU task. |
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
