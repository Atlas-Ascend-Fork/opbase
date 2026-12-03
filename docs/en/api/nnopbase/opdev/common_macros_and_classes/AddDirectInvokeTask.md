# AddDirectInvokeTask

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:26:00.607Z pushedAt=2026-12-01T08:17:17.167Z nl=2 -->

Adds a computation task to the executor through three lifecycle callbacks. The header file is `opdev/direct_invoke_task.h`.

```cpp
aclnnStatus op::AddDirectInvokeTask(
    const char* l0Name, uint32_t opType,
    DirectInvokePrepareFn prepare,
    DirectInvokeLaunchFn launch,
    DirectInvokeDestroyFn destroy,
    aclOpExecutor* executor, OpArgContext* args);
```

## Callbacks and Lifecycle

- `prepare(args, workspaceRequest, launchState)` runs synchronously at registration. The inputs for each call, such as implementation selection, tiling, and workspace size, all come from `args`. Operator-specific callbacks can reference immutable implementation metadata.
- `launch(launchState, args, stream)` submits the computation task at execution time and can contain multiple device tasks. The final input, output, and workspace addresses are read from the current `args`.
- `destroy(launchState)` destroys the non-empty state when registration fails or when the last launcher/cache owner releases it, including the partial state returned by a `prepare` failure. Each state is released exactly once. Stateless tasks can return an empty state, in which case `destroy` is not called.

All three callbacks must be non-empty and `noexcept`. opbase initializes the workspace request to `{nullptr, 0, 0}` and the state to empty.
Each size in `DirectInvokeWorkspaceRequest` corresponds to one workspace tensor allocated by the executor. opbase is responsible for alignment and memory reuse.
The size array must remain valid before the registration returns, for example, held by launchState. It cannot point to a `prepare` stack variable.

`args` must be created by `GetOpArgContext`, and all registration return paths are consumed by opbase.
Empty optional input tensors are allowed, but the output cannot be empty. The workspace parameter list at the operator entry must be empty or absent.
The callback module should cover the lifecycle of the executor and cache entry. Code and resources used by asynchronous device tasks must also remain alive until device execution completes. `destroy` is not a device completion notification.

## Computation, Cache, and DFX Contract

Tasks are unified as computation tasks. Internally they use the `DIRECT_INVOKE` category, which is independent of the device engine, and do not declare AiCore/AiCpu/Dvpp.
opbase retains input/output dump and applicable overflow checks, and does not report profiling at the callback boundary. Profiling of specific device tasks is handled by the actual dispatch path.

DirectInvoke and AiCore use the same set of L2 keys, OpExecCache, workspace memory planning, and cache publishing/eviction mechanism.
The difference lies in how the preparation result and dispatch logic are represented. No independent cache policy or implementation registry is introduced.

| Phase | AiCore | DirectInvoke |
| --- | --- | --- |
| Preparation | Tiling, kernel selection, workspace planning | `prepare` generates launchState and requests workspace. |
| Data held by cache | Dispatch configuration, tiling, and host parameters in LaunchArgCache | Replays object pointer and base address slot. The cache independently holds launchState and parameter snapshot. |
| Address relationship | AddLaunchTensor independently records address rules and updates runtime parameter slots on replay. | RecordAddrRule generates base address slot rules and directly binds the snapshot on replay, retaining view/storage/workspace offsets. |
| Hit execution | RunFromCache restores runtime parameters and dispatches them. | RunFromCache reads the base address slot and calls launch(state, args, stream) using the same launchState. |
| Activation and eviction | Framework Finalize/SetUse and cache manager | Reuses the same process. The last owner releases state. |

### First Execution and Hit

1. L2 looks up the cache by existing rules. On a hit, the cached executor is returned directly, without re-composition or calling `prepare`.
2. On a miss, `prepare` synchronously produces an address-independent preparation status. opbase allocates the workspace tensor and joins the existing computation graph.
3. Phase 2 binds the final address and calls launch. On success, one replay task is recorded, and the cache holds the parameter snapshot and shared state.
   After the executor completes, the cache is published by the existing process. On failure, the existing execution error handling process is followed, and no usable partial task sequence is published.
4. Subsequent hits replay using the current input/output storage addresses, workspace, and stream, skipping `prepare`.
   AiCore tasks and DirectInvoke tasks in the same queue maintain the order of first execution records. In the normal L2 cache hit path, a replay failure returns immediately without falling back to duplicate submission.
5. An explicit repeat executor uses the same preparation status. When the cache is unavailable, execution can still go through the launcher path. Whether repeat is allowed is determined by the original framework rules.
   A published cache cannot append tasks by going through the launcher again.

### Cache Call Sequence Comparison

The following shows the path of a successful first execution of a cacheable task and a subsequent L2 hit, omitting parameter checks, some DFX, and error branches.
The AiCore phase 1 example uses the branch that queries the workspace. The runtime return in the diagram indicates the dispatch result, not that device computation has completed.

#### AiCore

```mermaid
sequenceDiagram
    participant U as Caller
    participant L as L2 API
    participant E as Executor / AiCoreLauncher
    participant C as OpExecCache
    participant A as OpKernelBin / RtsArg
    participant R as Runtime

    Note over U,R: First call: cache miss
    U->>L: Phase 1: query workspace
    L->>C: GetFromCache(key)
    C-->>L: miss
    L->>E: CreatAiCoreKernelLauncher()
    E->>A: GetWorkspace / prepare kernel, tiling
    A-->>E: preparation result and workspace
    E->>E: save launcher context, construct graph
    L-->>U: executor, workspaceSize

    U->>E: Phase 2: CommonOpExecutorRun()
    E->>E: bind current address, Launch() in graph order
    E->>A: prepare run parameters, DoLaunch()
    A->>R: dispatch kernel
    R-->>A: dispatch success
    A->>C: DumpToCache() / save launch configuration
    Note over A,C: save LaunchArgCache, tiling, host parameters, and address rules
    A-->>E: success
    E->>C: Finalize() / SetUse()
    E-->>U: return execution status

    Note over U,R: Subsequent call: cache hit
    U->>L: Phase 1: same cache key, new address
    L->>C: GetFromCache(key)
    C-->>L: cache wrapper, workspaceSize
    L-->>U: cached executor, workspaceSize
    U->>E: Phase 2: CommonOpExecutorRun()
    E->>C: wrapper.Run() / OpExecCache::Run()
    C->>C: UpdateTensorAddr() updates parameter address slots
    C->>A: LaunchArgCache::RunFromCache()
    A->>R: re-dispatch using cached configuration
    R-->>A: dispatch status
    A-->>C: replay status
    C-->>E: replay status
    E-->>U: return execution status
```

#### DirectInvoke

```mermaid
sequenceDiagram
    participant U as Caller
    participant L as L2 API
    participant E as Executor / DirectInvokeLauncher
    participant C as OpExecCache
    participant D as DirectInvokeReplay
    participant P as Producer: prepare / launch
    participant R as Runtime

    Note over U,R: First call: cache miss
    U->>L: Phase 1: query workspace
    L->>C: GetFromCache(key)
    C-->>L: miss
    L->>E: AddDirectInvokeTask()
    E->>P: prepare(args)
    P-->>E: launchState, workspace request
    E->>E: fill workspace parameters, construct graph
    L-->>U: executor, workspaceSize

    U->>E: Phase 2: CommonOpExecutorRun()
    E->>E: bind current address, Launch() in graph order
    E->>P: launch(state, args, stream)
    P->>R: dispatch computation task
    R-->>P: dispatch success
    P-->>E: success
    E->>D: RecordReplay(): share state, copy args
    D->>C: RecordAddrRule() records tensor binding rules
    E->>C: NewLaunchCache(offset, runner, false)
    D->>C: save replay object pointer and base address slot
    Note over C,D: cache holds replay, replay holds parameter snapshot and shared state
    E->>C: Finalize() / SetUse()
    E-->>U: return execution status

    Note over U,R: Subsequent call: cache hit
    U->>L: Phase 1: same cache key, new address
    L->>C: GetFromCache(key)
    C-->>L: cache wrapper, workspaceSize
    L-->>U: cached executor, workspaceSize
    U->>E: Phase 2: CommonOpExecutorRun()
    E->>C: wrapper.Run() / OpExecCache::Run()
    C->>C: UpdateTensorAddr() updates base address slots
    C->>D: RunFromCache(stream, cacheBuf + offset)
    D->>D: bind snapshot from address slots, retain original offsets
    D->>P: launch(original state, snapshot args, current stream)
    P->>R: re-dispatch computation task
    R-->>P: dispatch status
    P-->>D: launch status
    D-->>C: replay status
    C-->>E: replay status
    E-->>U: return execution status
```

Both paths reuse the same set of L2 cache lookup, task order, and publish/reclaim mechanisms. On a hit, AiCore updates the runtime parameter address slots,
while DirectInvoke rebinds the tensor addresses in the parameter snapshot. Both skip phase 1 preparation and re-dispatch the task using the current stream.
Mixed tasks replay in the order of first execution records. In the normal L2 cache hit path described above, any task replay failure returns immediately.
An explicit repeat executor maintains the original framework failure handling behavior and is outside the "no duplicate submission" guarantee described above.

### Replay Records and DFX Boundary

Both AiCore and DirectInvoke adopt the `offset + runner` replay mechanism, and each task has a real replay function.
The DirectInvoke cache buffer only saves the replay object pointer and base address slot. The parameter snapshot and shared state are independently held by OpExecCache.
`Finalize` copies or moves the buffer byte by byte without changing object ownership. The address slot only saves the storage/workspace
base address. The snapshot retains viewOffset, storageOffset, and workspaceOffset to avoid duplicating offset accumulation.
AiCore's AddLaunchTensor maintains an independent implementation.

Each Task saves `offset`, the real `runner`, and the existing `op::CoreType` type marker. AiCore uses
`op::AI_CORE` by default and adopts the original DFX array, fill API, and release logic. DirectInvoke uses `op::DIRECT_INVOKE`.
The context is saved by DirectInvokeReplay and restored by the runner. Device task reporting is handled by the actual dispatch path.
No additional CachedTaskDfx, task ID, or parallel taskHasDfx marker array is introduced.

Replay runs in the unified task queue order, but only AiCore tasks consume and advance the original DFX array index.
DirectInvoke tasks do not occupy DFX array entries. If a dispatch fails, the current replay returns immediately and skips the remaining tasks.
The profiling guard of AiCore tasks completes normally on a failure-triggered return.
Normal dump, exception dump, overflow, parameter recording, and level 2 profiling continue to follow the original CheckCacheable constraints.

### Responsibilities of state and Parameter Snapshot

The information required by `launch` is provided jointly by **launchState, current args, and stream**.
launchState corresponds to AiCore's tiling/dispatch preparation result. The cache directly shares it without reinterpreting or copying the internal structure.
The parameter snapshot saves supported parameter values and the tensor's shape, stride, dtype, format, and offset.
At execution time, only the address is rebound. The identity of the original tensor/aclStorage object is not required to be retained.
For parameter types that cannot be copied or address relationships that cannot be established, the framework gives up caching for this call, and the normal launch still executes.

- The dynamic input of `prepare` comes from `args` and is included in the existing cache key by the L2 API that calls it. As with AiCore, the same key should correspond to an equivalent preparation result.
- launchState does not save the input/output/workspace addresses to be rebound, nor does it borrow pointers to args, tensor descriptions, or attribute containers.
- The `launch` of a reusable task treats parameter metadata as read-only. All tasks read the final address in the current call and do not access `args` or its description objects after returning.
- The same state can be reused across executors and multiple launches. The computation semantics cannot depend on the number of previous launches. Call-level temporary data is placed in the current workspace or local variables.
- As with the AiCore cache, the same cache entry does not support concurrent execution. DirectInvoke does not provide additional concurrency synchronization for shared state.
- Framework constraints such as dynamic output shapes and existing DFX can still prohibit caching or repeat. Registration does not re-enable reuse that has been prohibited.
- `destroy` runs exactly once when the last launcher/cache owner releases it, and may be called by the cache GC thread. It cannot depend on the registration thread's TLS or an implicit current device context.
- Ownership of `state` does not mean the device task has completed. The resources and callback module that asynchronous dispatch depends on are still guaranteed valid by the producer.

## API Migration

The original task description structure, taskConfig, engine type, and producer cache policy have been removed.
The caller directly passes three callbacks. The static descriptor previously passed through taskConfig can be referenced by the operator-specific `prepare` callback. Data that changes per call should be encoded as regular `args` parameters.
This is an incompatible API change. The caller and opbase must be recompiled together, and no old API alias is retained.
