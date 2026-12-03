# aicpu\_ext\_info\_handle

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:23:53.106Z pushedAt=2026-12-01T08:17:17.121Z nl=2 -->

The APIs described in this section are reserved and may be changed or deprecated in the future. Therefore, you are not advised to pay attention to or use these APIs.

**Table 1** API list

| API Definition | Function |
| --- | --- |
| AicpuExtInfoHandler(const std::string &nodeName, const uint32_t inputNum, const uint32_t outputNum, const ge::UnknowShapeOpType unknownType) | Constructs an instance of the class that manages AI CPU extended parameters. |
| nodeName_(nodeName) | Operator name. |
| inputNum_(inputNum) | Number of operator inputs. |
| outputNum_(outputNum) | Number of operator outputs. |
| unknownType_(unknownType) | Operator type. |
| AicpuExtInfoHandler() | Default constructor of the AI CPU extended parameter management class. Creates an empty instance with no operator specified. |
| GenTfExtBuffer(const FVector<const aclTensor *> &inputs, const FVector<aclTensor*> &outputs, std::string &taskExtInfo) | Generates extended parameters for the TensorFlow operator framework. |
| GenCCExtBuffer(const FVector<const aclTensor *> &inputs, const FVector<aclTensor*> &outputs, std::string &taskExtInfo) | Generates extended parameters for the CANN operator framework. |
| Parse(const std::string &extInfo, uint8_t *hostAddr) | Parses extended parameters. |
| UpdateInputShape(const uint32_t inputIndex, const gert::Shape &inputShape) | Updates the input shape in an extended parameter. |
| UpdateOutputShape(const uint32_t outputIndex, const gert::Shape &outputShape) | Updates the output shape in an extended parameter. |
| GetOutputShapeAndType(const uint32_t outputIndex, gert::Shape &shape, ge::DataType &dataType) | Obtains shapes and data types of an extended parameter. |
| CopyH2D(const aclrtStream stream, const aclOpExecutor *executor, const uint64_t deviceExtMemSize, uint64_t &deviceCacheOffset) | Copies extended parameters from the host side to the device side. |
| CopyOutputShapeD2H() | Copies the updated output shape of an operator back from the device side to the host side. |
| GetExtInfoDeviceBuffer(const aclOpExecutor *executor, const uint64_t deviceExtMemSize, uint64_t &deviceCacheOffset) | Obtains the device-side reserved memory address for extended parameters. |
| GenerateKernelId() | Generates a kernel ID. |
| UpdateOutputShapeFromExtInfo(const FVector<aclTensor *> &outputs, aclrtStream stream) | Updates output shapes from the device side to the host side. |
| UpdateInputAndOutputShape(const FVector<const aclTensor *> &inputs, const FVector<aclTensor*> &outputs, aclrtStream stream, const aclOpExecutor *executor, const uint64_t deviceExtMemSize, uint64_t &deviceCacheOffset) | Updates the actual input and output shapes from the host side to the device side before the second-phase execution. |
| bool HasWorkspaceInfo() const | Queries whether the extended parameters parsed by Parse contain a workspace record. Returns true if the record exists, and false otherwise. The existence of a record does not mean the workspace address has been updated. |
| aclnnStatus UpdateWorkspaceInfo(uint64_t size, uint64_t addr) | Updates the existing workspace record on the host side. size is the original number of bytes required by the current operator and is greater than 0. addr is the actual device address of the workspace and is non-zero.<br>Returns ACLNN_SUCCESS on success. Returns an error code when no record exists, size is 0, or addr is 0. The caller is responsible for ensuring the address and length are valid. After the update, the existing parameter delivery process passes them to the device. |
| SetSpace(void *space) | Sets the task space to be used. |
| ParseExtShapeType(AicpuExtInfo &aicpuExtInfo) | Parses shapes and data types in an extended parameter. |
| ParseExtInputShape(AicpuExtInfo &aicpuExtInfo) | Parses the input shape in an extended parameter. |
| ParseExtOutputShape(AicpuExtInfo &aicpuExtInfo) | Parses the output shape in an extended parameter. |
| AppendExtOpName(std::string &taskExtInfo) | Appends an operator name to an extended parameter. |
| AppendExtShapeType(std::string &taskExtInfo) | Appends shapes and data types to an extended parameter. |
| AppendExtBitMap(std::string &taskExtInfo) | Appends a bitmap to an extended parameter. |
| AppendExtInfoShape(const FVector<const aclTensor *> &tensors, const aicpu::FWKAdapter::FWKTaskExtInfoType type, std::string &taskExtInfo, bool isTf = false) | Appends shapes to an extended parameter. |
| AppendSessionInfo(std::string &taskExtInfo) | Appends a session to an extended parameter. |
| UpdateShape(const gert::Shape &shape, AicpuShapeAndType *const shapeAndType) | Updates a shape. |
| GetShapeAndType(const AicpuShapeAndType &shapeAndType, gert::Shape &shape, ge::DataType &dataType) | Obtains shapes and data types of an extended parameter. |
