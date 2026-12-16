# AicpuTaskSpace Class

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:24:16.777Z pushedAt=2026-12-01T08:17:17.128Z nl=2 -->

Manages the logic related to AI CPU task reuse, including creating and searching for a task.

The definition is as follows:

```cpp
class AicpuTaskSpace {
public:
    AicpuTaskSpace(const std::string &opType,
                   const ge::UnknowShapeOpType unknownType = ge::DEPEND_IN_SHAPE,
                   const bool isTf = false)
        : opType_(opType), unknownType_(unknownType), isTf_(isTf) {}
    AicpuTask *FindTask(aclOpExecutor *executor, op::OpArgContext *args,
                        const FVector<const aclTensor *> &inputs);
    AicpuTask* FindTaskImpl(aclOpExecutor* executor, op::OpArgContext* args, const FVector<const aclTensor*>& inputs,
                            bool hasWorkspaceInfo);
    AicpuTask *GetOrCreateTask(aclOpExecutor *executor, const FVector<std::string> &attrNames,
                               op::OpArgContext *args);
    AicpuTask* GetOrCreateTaskImpl(aclOpExecutor* executor, const FVector<std::string>& attrNames,
                                   op::OpArgContext* args, bool hasWorkspaceInfo);
    void SetRef(const size_t index, const bool isInput = true);
    bool IsRef(const size_t index, const bool isInput = true) const;
    uint64_t CalcHostInputDataSize(const FVector<const aclTensor *> &inputs, size_t alignBytes) const;
    uint64_t CalcDeviceCacheSize(const FVector<const aclTensor *> &inputs,
                                 std::unique_ptr<AicpuTask> &aicpuTask) const;
    void Clear()
    {
        hashMap_.clear();
    }
    friend class AicpuTask;
private:
    static constexpr uint64_t kHashSeed = 0x9e3779b9U;
    static size_t GenHashBinary(const uint8_t *addr, uint32_t len);
    size_t GenTaskKey(uint8_t inputKey[], size_t &keyLen, op::OpArgContext *args,
                      const FVector<const aclTensor *> &inputs) const;
    const std::string opType_;
    const ge::UnknowShapeOpType unknownType_;
    const bool isTf_;
    bool hasInit_ = false;
    std::set<size_t> inputRefIndexes_;
    std::set<size_t> outputRefIndexes_;
    std::mutex mutex_;
    using HashMap = std::unordered_map<size_t, std::vector<std::unique_ptr<AicpuTask>>>;
    HashMap hashMap_;
};
```

## Constructor Parameters

| Parameter | Type | Required and Default Value | Description and Constraints |
| --- | --- | --- | --- |
| `opType` | `const std::string &` | Required, with no default value | Operator type name corresponding to this task space. Must be consistent with the target operator. |
| `unknownType` | `const ge::UnknowShapeOpType` | Optional, defaulting to `ge::DEPEND_IN_SHAPE` | Dynamic shape handling category of the operator. |
| `isTf` | `const bool` | Optional, defaulting to `false` | `true` uses the TensorFlow path, and `false` uses the CANN path. |

For details about the members in this class, see the following table.

**Table 1** AicpuTaskSpace class members

| Attribute | Type | Default Value | Description |
| --- | --- | --- | --- |
| `kHashSeed` | `static constexpr uint64_t` | `0x9e3779b9U` | Key value seed of the hash table that stores the map of a task. |
| `opType_` | `const std::string` | Initialized by the `opType` constructor parameter, with no default value | Operator name. |
| `unknownType_` | `const ge::UnknowShapeOpType` | Initialized by the `unknownType` constructor parameter; `ge::DEPEND_IN_SHAPE` when the argument is omitted | Dynamic shape handling category of the operator. |
| `isTf_` | `const bool` | Initialized by the `isTf` constructor parameter; `false` when the argument is omitted | Indicates whether a third-party operator framework or the CANN operator framework is used.<br>  - `true`: A third-party operator framework is used. Currently, only the TensorFlow framework is supported.<br>  - `false`: The CANN operator framework is used. |
| `hasInit_` | `bool` | `false` | Indicates whether the task is initialized. |
| `inputRefIndexes_` | `std::set<size_t>` | Empty set | Stores the indexes of inputs marked as reference type (ref). |
| `outputRefIndexes_` | `std::set<size_t>` | Empty set | Stores the indexes of outputs marked as reference type (ref). |
| `mutex_` | `std::mutex` | Default constructed, initially unlocked | Mutex of the task map. |
| `hashMap_` | `HashMap` | Empty container | Hash table that stores tasks. |

## Member Function Parameters

Except for `isInput`, the following parameters must be explicitly provided and have no default value. Indexes start from 0.

| Parameter | Type | Required | Value Range | Default Value | Description and Constraints |
| --- | --- | --- | --- | --- | --- |
| `executor` | `aclOpExecutor *` | Required | A valid non-null executor pointer | None | Used for list expansion and device cache budget update. |
| `args` | `op::OpArgContext *` | Required | A valid non-null argument context pointer | None | The context contains inputs, outputs, and attributes, and is used for list expansion and task key generation. The API borrows this object and does not transfer ownership. |
| `inputs` | `const FVector<const aclTensor *> &` | Required | A valid input list that can contain empty input slots | None | The data type and view format of inputs participate in task key generation. Empty input slots are skipped. |
| `attrNames` | `const FVector<std::string> &` | Required | A name list that corresponds one-to-one with the attribute list; an empty container when there are no attributes | None | The quantity and order should be consistent with the attribute list in `args`. |
| `hasWorkspaceInfo` | `bool` | Required | `true` or `false` | None | Indicates whether to use the task layout with workspace extension records. Lookup must be consistent with creation. When the CANN path is `true`, the corresponding workspace parameters should be provided. |
| `index` | `const size_t` | Required | A valid index of the corresponding input or output list, starting from 0 | None | The list is selected by `isInput`. The caller must ensure that the index is valid. The method itself does not check the upper bound. `SetRef` should be called before the first task is created. After `hasInit_` becomes `true`, the reference set is no longer modified. |
| `isInput` | `const bool` | Optional | `true` or `false` | `true` | `true` selects the input, and `false` selects the output. |
| `inputs` | `const FVector<const aclTensor *> &` | Required | A valid input list that can contain empty input slots | None | Counts the bytes of host inputs by storage shape and aligns them separately, skipping null pointers and non-host inputs. |
| `alignBytes` | `size_t` | Required | A value greater than 0 for valid capacity calculation; actual task paths use 4 or 64 | None | Indicates the alignment granularity, in bytes. When 0 is passed, the current implementation counts the value as 0. |
| `inputs` | `const FVector<const aclTensor *> &` | Required | A valid input list that can contain empty input slots | None | Used to count the device cache size required by the inputs. |
| `aicpuTask` | `std::unique_ptr<AicpuTask> &` | Required | A smart pointer reference that holds a valid and initialized task | None | Used to read the device extension information length and alignment granularity. Does not transfer task ownership. |

`Clear()` has no parameters.
