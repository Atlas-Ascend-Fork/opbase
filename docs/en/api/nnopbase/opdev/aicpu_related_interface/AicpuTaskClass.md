# AicpuTask Class

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:24:09.496Z pushedAt=2026-12-01T08:17:17.126Z nl=2 -->

Manages parameters and methods related to AI CPU tasks, including task assembly, initialization, delivery, and execution.

The definition is as follows:

```cpp
class AicpuTask {
public:
    // opType is the operator type name, and unknownType is the dynamic shape handling category. Neither has a default value.
    AicpuTask(const std::string &opType, const ge::UnknowShapeOpType unknownType)
        : opType_(opType), unknownType_(unknownType) {}
    virtual ~AicpuTask() = default;
    // Initializes task parameters and extended information: inputs/outputs are the input and output tensor lists, and attrs is the attribute map.
    // Implemented by a derived class. Returns ACLNN_SUCCESS on success; otherwise, returns a specific error code.
    virtual aclnnStatus Init(const FVector<const aclTensor *> &inputs, const FVector<aclTensor *> &outputs,
                             const AicpuAttrs &attrs) = 0;
    // Delivers the task after SetIoTensors succeeds. executor is a valid executor, and stream is the stream for this execution.
    // Returns ACLNN_SUCCESS on success; otherwise, returns a specific error code. Success does not mean that all paths have synchronously completed device computation.
    virtual aclnnStatus Run(aclOpExecutor *executor, aclrtStream stream) = 0;
    // Refreshes input, output, shapes, and existing workspace records from args before execution. executor and args must be valid.
    // This method borrows args. Returns ACLNN_SUCCESS on success; otherwise, returns a specific error code.
    aclnnStatus SetIoTensors(aclOpExecutor *executor, op::OpArgContext *args);
    friend class AicpuTaskSpace;
    // space is the address of the AicpuTaskSpace to which the task belongs, and it remains valid throughout the task lifecycle. This method does not return a value.
    void SetSpace(void *space)
    {
        space_ = space;
    }
    // If visit is true, the task is occupied; if false, the occupancy is released. This method does not wait for device tasks to complete and does not return a value.
    void SetVisit(bool visit);
protected:
    const std::string opType_;
    const ge::UnknowShapeOpType unknownType_;
    std::unique_ptr<AicpuArgsHandler> argsHandle_;
    std::unique_ptr<AicpuExtInfoHandler> extInfoHandle_;
    uint64_t launchId_ = 0U;
    uint64_t summaryItemId_ = 0U;
    void *space_ = nullptr;
    FVector<const aclTensor *> inputs_;
    FVector<aclTensor *> outputs_;
    // The length may not suffice. Consider making the length extensible later.
    uint8_t inputKey_[kAicpuKeyBufLen] = {};
    size_t keyLen_ = 0;
    bool isVisit_ = false;
    uint64_t deviceExtMemSize_ = 0;
    uint64_t deviceCacheOffset_ = 0;
};
```

For details about the members in this class, see the following table.

**Table 1** AicpuTask class members

| Attribute | Type | Default Value | Description |
| --- | --- | --- | --- |
| opType_ | const std::string | "" | Name of the AI CPU operator corresponding to a task. |
| unknownType_ | const ge::UnknowShapeOpType | None (passed through the constructor) | Dynamic shape handling category of the operator. For details, see the ge::UnknowShapeOpType enum. |
| argsHandle_ | std::unique_ptr\<AicpuArgsHandler\> | null | Object for managing task encapsulation parameters. |
| extInfoHandle_ | std::unique_ptr\<AicpuExtInfoHandler\> | null | Object for managing extended task encapsulation parameters. |
| launchId_ | uint64_t | 0 | ID of a profiling task. |
| summaryItemId_ | uint64_t | 0 | ID of a summary item. |
| space_ | void* | null | Task management set to which a task belongs. |
| inputs_ | FVector<const aclTensor *> | null | List of input tensor pointers of the operator corresponding to a task. |
| outputs_ | FVector<const aclTensor *> | null | List of output tensor pointers of the operator corresponding to a task. |
| inputKey_ | uint8_t [kAicpuKeyBufLen] | 0 | Key field corresponding to a task. |
| keyLen_ | size_t | 0 | Length of the key field. |
| isVisit_ | bool | false | Whether the current task is in use. |
| deviceExtMemSize_ | uint64_t | 0 | Memory reserved on the device. |
| deviceCacheOffset_ | uint64_t | 0 | Offset of the reserved device memory. |
