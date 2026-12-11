# nnopbase API List

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:43:44.629Z pushedAt=2026-12-01T08:17:17.545Z nl=2 -->

Both CANN built-in operators and custom operators (for example, Transformer and NN operators) can call underlying operators through the aclnn APIs (also known as the [L2 APIs](#level-2)).

**For implementing aclnn APIs**, this section provides the dependent underlying **framework capability APIs** and **basic tensor operation APIs** (also known as the [L0 APIs](#level-0)).

- **Framework capability APIs**:

  The APIs for purposes such as operator executor (OpExecutor) handling and data type/format/shape operations, as shown in [Table 1](#table1). They also include commonly used classes and macros. For details, see [Table 2](#table2) and [Table 3](#table3).

- **Basic tensor operation APIs**:

  The APIs for purposes such as tensor data type conversion and shape reconstruction, as shown in [Table 4](#table4).

## Framework APIs

**Header files**: When calling the APIs in this chapter, include the required header files according to the actual situation. They are generally defined in the `${INSTALL_DIR}/include` directory, where \$\{INSTALL\_DIR\} indicates the path after CANN software installation. For example, if the installation is performed by the root user, the path after installation is `/usr/local/Ascend/cann`.

**Table 1** API list <a id="table1"></a>

| API Category | Description | Header File |
| --- | --- | --- |
| [bfloat16](bfloat16/bfloat16.md) | Describes the implementation class of the bfloat16 data type on the CPU. | aclnn/opdev/bfloat16.h |
| [common_types](common_types/common_types.md) | Describes basic aclnn data structures such as `aclTensor` and `aclScalar`. | aclnn/opdev/common_types.h |
| [data_type_utils](data_type_utils/data_type_utils.md) | Provides basic APIs related to data types, for example, the API for obtaining the size of a specified data type. | aclnn/opdev/data_type_utils.h |
| fast_vector | Describes the FastVector data type, which is an efficient vector data structure implemented in aclnn.<br>**Note: The APIs defined in this header file are reserved and can be ignored.** | aclnn/opdev/fast_vector.h |
| [format_utils](format_utils/format_utils.md) | Provides basic APIs related to the format. | aclnn/opdev/format_utils.h |
| [fp16_t](fp16_t/fp16_t.md) | Describes the implementation classes of the float16 data type on the CPU. | aclnn/opdev/fp16_t.h |
| [float4_e1m2](float4_e1m2/float4_e1m2.md) | Describes the implementation class of the Float4E1M2 data type on the CPU. | aclnn/opdev/float4_e1m2.h |
| [float4_e2m1](float4_e2m1/float4_e2m1.md) | Describes the implementation class of the Float4E2M1 data type on the CPU. | aclnn/opdev/float4_e2m1.h |
| [float6_e2m3](float6_e2m3/float6_e2m3.md) | Describes the implementation class of the Float6E2M3 data type on the CPU. | aclnn/opdev/float6_e2m3.h |
| [float6_e3m2](float6_e3m2/float6_e3m2.md) | Describes the implementation class of the Float6E3M2 data type on the CPU. | aclnn/opdev/float6_e3m2.h |
| [float8_e4m3fn](float8_e4m3fn/float8_e4m3fn.md) | Describes the implementation class of the Float8E4M3FN data type on the CPU. | aclnn/opdev/float8_e4m3fn.h |
| [float8_e5m2](float8_e5m2/float8_e5m2.md) | Describes the implementation class of the Float8E5M2 data type on the CPU. | aclnn/opdev/float8_e5m2.h |
| [float8_e8m0](float8_e8m0/float8_e8m0.md) | Describes the implementation class of the Float8E8M0 data type on the CPU. | aclnn/opdev/float8_e8m0.h |
| [hifloat4](hifloat4/hifloat4.md) | Describes the implementation class of the HiFloat4 data type on the CPU. | aclnn/opdev/hifloat4.h |
| [hifloat8](hifloat8/hifloat8.md) | Describes the implementation class of the HiFloat8 data type on the CPU. | aclnn/opdev/hifloat8.h |
| [framework_op](framework_op/framework_op.md) | Describes the capability provided by the framework for copying data from the host to the device. | aclnn/opdev/framework_op.h |
| make_op_executor | Provides the macro declaration for initializing `aclOpExecutor`.<br>**Note: The APIs defined in this header file are reserved and can be ignored.** | aclnn/opdev/make_op_executor.h |
| [object](object/object.md) | Describes the base class `Object` of basic data structures such as `aclTensor` in `aclnn`, which is used to overload and implement the `new` and `delete` methods. | aclnn/opdev/object.h |
| [op_arg_def](op_arg_def/op_arg_def.md) | Describes the `OpArgContext` class in detail and provides macro declarations such as `OP_INPUT` for external use. | aclnn/opdev/op_arg_def.h |
| [op_cache](op_cache/op_cache.md) | Describes the `OpExecCache` class and related classes in detail, which are used to cache aclnn and improve runtime performance. | aclnn/opdev/op_cache.h |
| [op_cache_container](op_cache_container/op_cache_container.md) | Describes the aclnn cache container with least recently used (LRU) mechanism. | aclnn/opdev/op_cache_container.h |
| [op_config](op_config/op_config.md) | Provides configurations related to operator running, such as the deterministic computation switch. | aclnn/opdev/op_config.h |
| [op_def](op_def/op_def.md) | Defines basic enumerations and constants, such as the precision mode `OpImplMode`. | aclnn/opdev/op_def.h |
| [op_dfx](op_dfx/op_dfx.md) | Describes the `DfxGuard` class, which is used for API printing and profiling reporting. | aclnn/opdev/op_dfx.h |
| [aclnn return code](aclnn_return_code/aclnn_return_code.md) | Defines the aclnn error codes. | aclnn/opdev/op_errno.h |
| [op_executor](op_executor/op_executor.md) | Describes the `aclOpExecutor` class in detail. | aclnn/opdev/op_executor.h |
| [op_log](op_log/op_log.md) | Defines the log printing macro in aclnn. | aclnn/opdev/op_log.h |
| [platform](platform/platform.md) | Describes the `PlatformInfo` class in detail, which is used to store SoC platform information. | aclnn/opdev/platform.h |
| [pool_allocator](pool_allocator/pool_allocator.md) | Describes the `PoolAllocator` class in detail, which is used to implement the CPU memory pool inside aclnn. | aclnn/opdev/pool_allocator.h |
| [shape_utils](shape_utils/shape_utils.md) | Provides basic operations related to the shape, such as shape printing. | aclnn/opdev/shape_utils.h |
| [small_vector](small_vector/small_vector.md) | Describes the `SmallVector` class, which is an efficient vector data structure implemented in aclnn and is mainly used in scenarios where the known data size is small. | aclnn/opdev/small_vector.h |
| [tensor_view_utils](tensor_view_utils/tensor_view_utils.md) | Provides basic operations on the `View` class, for example, determining whether `aclTensor` is contiguous. | aclnn/opdev/tensor_view_utils.h |
| [data_type_utils](op_common_related_interface/data_type_utils.md) | Provides basic APIs related to the data type, for example, checking whether a specified data type is an integer. | aclnn/opdev/op_common/data_type_utils.h<br>**Note: This header file will be deprecated in later versions. Use the APIs defined in aclnn/opdev/data_type_utils.h instead.** |
| [aicpu_args_handler](aicpu_related_interface/aicpu_args_handler.md) | Provides the handling logic of combined computation tasks related to the AI CPU, for example, the API for combining parameters related to computation tasks. | aclnn/opdev/aicpu/aicpu_args_handler.h |
| [aicpu_ext_info_handle](aicpu_related_interface/aicpu_ext_info_handle.md) | Provides the handling logic of extended parameters of computation tasks related to the AI CPU, for example, the API for combining and parsing extended parameters. | aclnn/opdev/aicpu/aicpu_ext_info_handle.h |
| [aicpu_task](aicpu_related_interface/aicpu_task.md) | Provides logic for setting and delivering AI CPU tasks, for example, setting which AI CPU operator to be called and setting the operator input and output. | aclnn/opdev/aicpu/aicpu_task.h |
| [aicpu_utils](aicpu_related_interface/aicpu_utils.md) | Describes the common APIs required by AI CPU tasks. | aclnn/opdev/aicpu/aicpu_utils.h |

**Table 2** Commonly used macros  <a id="table2"></a>

| Macro | Description | Header File |
| --- | --- | --- |
| [DFX_IN](common_macros_and_classes/DFX_IN.md) | Packs all API input parameters on the host in `L2_DFX_PHASE_1`. | aclnn/opdev/op_dfx.h |
| [DFX_OUT](common_macros_and_classes/DFX_OUT.md) | Packs all API output parameters on the host in `L2_DFX_PHASE_1`. | aclnn/opdev/op_dfx.h |
| [L0_DFX](common_macros_and_classes/L0_DFX.md) | Must be used in the L0 API on the host to print the API and input parameters in the L0 API. | aclnn/opdev/op_dfx.h |
| [L2_DFX_PHASE_1](common_macros_and_classes/L2_DFX_PHASE_1.md) | Must be called at the beginning of the first-phase API to print the API and input parameters in the first phase. | aclnn/opdev/op_dfx.h |
| [L2_DFX_PHASE_2](common_macros_and_classes/L2_DFX_PHASE_2.md) | Must be called at the beginning of the second-phase API for API printing. | aclnn/opdev/op_dfx.h |
| [OP_TYPE_REGISTER](common_macros_and_classes/OP_TYPE_REGISTER.md) | Must be used at the beginning of the L0 API to register the L0 operator. | aclnn/opdev/op_dfx.h |
| [OP_ATTR](common_macros_and_classes/OP_ATTR.md) | Packs operator attribute parameters in `ADD_TO_LAUNCHER_LIST_AICORE`. | aclnn/opdev/op_arg_def.h |
| [OP_EMPTY_ARG](common_macros_and_classes/OP_EMPTY_ARG.md) | Serves as a placeholder for an empty input or output in `ADD_TO_LAUNCHER_LIST_AICORE`. | aclnn/opdev/op_arg_def.h |
| [OP_INPUT](common_macros_and_classes/OP_INPUT.md) | Packs operator input `aclTensor` in `ADD_TO_LAUNCHER_LIST_AICORE`. | aclnn/opdev/op_arg_def.h |
| [OP_MODE](common_macros_and_classes/OP_MODE.md) | Packs operator runtime options in `ADD_TO_LAUNCHER_LIST_AICORE`, such as whether to enable HF32. | aclnn/opdev/op_arg_def.h |
| [OP_OUTPUT](common_macros_and_classes/OP_OUTPUT.md) | Packs operator output `aclTensor` in `ADD_TO_LAUNCHER_LIST_AICORE`. | aclnn/opdev/op_arg_def.h |
| [OP_OUTSHAPE](common_macros_and_classes/OP_OUTSHAPE.md) | Sets `aclTensor` for storing the output shape for class-3 operators in `ADD_TO_LAUNCHER_LIST_AICORE`. | aclnn/opdev/op_arg_def.h |
| [OP_OPTION](common_macros_and_classes/OP_OPTION.md) | Packs the precision mode specified by the operator in `ADD_TO_LAUNCHER_LIST_AICORE`. | aclnn/opdev/op_arg_def.h |
| [OP_WORKSPACE](common_macros_and_classes/OP_WORKSPACE.md) | Packs the `workspace` parameter explicitly specified by the operator in `ADD_TO_LAUNCHER_LIST_AICORE`. | aclnn/opdev/make_op_executor.h |
| [CREATE_EXECUTOR](common_macros_and_classes/CREATE_EXECUTOR.md) | Creates a `UniqueExecutor` object, which is the factory class of `aclOpExecutor`. | aclnn/opdev/make_op_executor.h |
| [INFER_SHAPE](common_macros_and_classes/INFER_SHAPE.md) | Runs the `infershape` function of a specified operator to infer the output shape. | aclnn/opdev/make_op_executor.h |
| [ADD_TO_LAUNCHER_LIST_AICORE](common_macros_and_classes/ADD_TO_LAUNCHER_LIST_AICORE.md) | Creates an execution task for an AI Core operator and adds the task to the aclOpExecutor execution queue. This API is executed in the second phase. | aclnn/opdev/make_op_executor.h |
| [OP_ATTR_NAMES](common_macros_and_classes/OP_ATTR_NAMES.md) | Packs the character type attributes of an AI CPU operator. It is a vector of string type. | aclnn/opdev/aicpu/aicpu_task.h |
| [ADD_TO_LAUNCHER_LIST_AICPU](common_macros_and_classes/ADD_TO_LAUNCHER_LIST_AICPU.md) | Creates an execution task for an AI CPU operator and adds the task to the `aclOpExecutor` execution queue. This API is executed in the second phase. | aclnn/opdev/aicpu/aicpu_task.h |
| [REGISTER_AICPU_WORKSPACE_TILING](common_macros_and_classes/REGISTER_AICPU_WORKSPACE_TILING.md) | Registers the Tiling function of an AICPU operator to calculate the workspace size required for intermediate kernel computation in advance, so that the framework can plan and pass the pre-allocated workspace. | aclnn/opdev/aicpu/aicpu_task.h |

**Table 3** Commonly used classes and structs  <a id="table3"></a>

| Class/Struct | Description | Header File |
| --- | --- | --- |
| aclOpExecutor | Represents an operator executor and records the context structure of the entire host-side API runtime information, such as the computation graph during L2 API execution, L0 operator launch subtasks, and workspace address and size.<br>The member variables defined in this class are private. Developers do not need to pay attention to them. For the defined member functions, see [op_executor](op_executor/op_executor.md). | aclnn/opdev/op_executor.h |
| aclTensor | Represents a tensor object, including information such as the shape, dtype, format, and address that describe the tensor. The data can be stored on the host or the device.<br>The member variables defined in this class are private. Developers do not need to pay attention to them. For the defined member functions, see [common_types](common_types/common_types.md). | aclnn/opdev/common_types.h |
| aclScalar | Represents a scalar object. The data is generally stored on the host.<br>The member variables defined in this class are private. Developers do not need to pay attention to them. For the defined member functions, see [common_types](common_types/common_types.md). | aclnn/opdev/common_types.h |
| aclTensorList | Represents a list object composed of a group of aclTensor objects.<br>The member variables defined in this class are private. Developers do not need to pay attention to them. For the defined member functions, see [common_types](common_types/common_types.md). | aclnn/opdev/common_types.h |
| aclScalarList | Represents a list object composed of a group of aclScalar objects.<br>The member variables defined in this class are private. Developers do not need to pay attention to them. For the defined member functions, see [common_types](common_types/common_types.md). | aclnn/opdev/common_types.h |
| aclBoolArray | Represents a boolean array object. The data is generally stored on the host.<br>The member variables defined in this class are private. Developers do not need to pay attention to them. For the defined member functions, see [common_types](common_types/common_types.md). | aclnn/opdev/common_types.h |
| aclIntArray | Represents an int64_t array object. The data is generally stored on the host.<br>The member variables defined in this class are private. Developers do not need to pay attention to them. For the defined member functions, see [common_types](common_types/common_types.md). | aclnn/opdev/common_types.h |
| aclFloatArray | Represents an fp32 array object. The data is generally stored on the host.<br>The member variables defined in this class are private. Developers do not need to pay attention to them. For the defined member functions, see [common_types](common_types/common_types.md). | aclnn/opdev/common_types.h |
| aclFp16Array | Represents an fp16 array object. The data is generally stored on the host.<br>The member variables defined in this class are private. Developers do not need to pay attention to them. For the defined member functions, see [common_types](common_types/common_types.md). | aclnn/opdev/common_types.h |
| aclBf16Array | Represents a bf16 array object. The data is generally stored on the host.<br>The member variables defined in this class are private. Developers do not need to pay attention to them. For the defined member functions, see [common_types](common_types/common_types.md). | aclnn/opdev/common_types.h |
| SmallVector | This class uses an internal memory pool to implement a vector container. Its basic functions are the same as those of the std::vector container in the C++ standard library. Memory needs no re-allocation each time the capacity is expanded, avoiding performance impact. Its member variables are private. Developers do not need to pay attention to them. For the defined member functions, see [small_vector](small_vector/small_vector.md). | aclnn/opdev/small_vector.h |
| OpExecMode | An enumeration class that represents the operator running mode. For the definition, see [OpExecMode](common_macros_and_classes/OpExecMode.md). | aclnn/opdev/op_def.h |
| OpImplMode | An enumeration class that represents the operator precision mode. For the definition, see [OpImplMode](common_macros_and_classes/OpImplMode.md). | aclnn/opdev/op_def.h |

> **Usage of the SmallVector class**:
>
> - `op::FVector`: SmallVector whose storage capacity length is 8.
>
>   ```cpp
>   namespace op {
>   template<typename T, size_t N = 8>
>   using FVector = op::internal::SmallVector<T, N, op::internal::PoolAllocator<T>>;
>   }
>   ```
>
> - `op::Strides`: FVector whose storage capacity length is 25. It has int64_t elements and stores the stride information.
>
>   ```cpp
>   namespace op {
>   constexpr uint64_t MAX_DIM_NUM = 25;
>   using Strides = FVector<int64_t, MAX_DIM_NUM>;
>   }
>   ```
>
> - `op::ShapeVector`: FVector whose storage capacity length is 25. It has int64_t elements and stores the shape information. <a id="shapevector"></a>
>
>   ```cpp
>   namespace op {
>   constexpr uint64_t MAX_DIM_NUM = 25;
>   using ShapeVector = FVector<int64_t, MAX_DIM_NUM>;
>   }
>   ```

## Basic Tensor Operation APIs <a id="table4"></a>

**Table 4** API list

| API Name | Description | Header File |
| --- | --- | --- |
| [Cast](L0/Cast.md) | Converts the input tensor to the specified data type. | aclnn_kernels/cast.h |
| [Contiguous](L0/Contiguous.md) | Converts a non-contiguous tensor to a contiguous tensor. | aclnn_kernels/contiguous.h |
| [ViewCopy](L0/ViewCopy.md) | Copies a contiguous tensor to a contiguous or non-contiguous tensor. | aclnn_kernels/contiguous.h |
| [Pad](L0/Pad.md) | Pads each dimension of the input tensor according to the paddings size. The padding value is 0. | aclnn_kernels/pad.h |
| [Reshape](L0/Reshape.md) | Converts the shape of the input tensor x to the shape specified by the second parameter of this function. | aclnn_kernels/reshape.h |
| [Slice](L0/Slice.md) | Extracts the required slice from the input tensor. | aclnn_kernels/slice.h |
| [Transpose](L0/Transpose.md) | Transposes the shape of the input tensor x according to the permutation (perm) of the specified dimensions and outputs the result. | aclnn_kernels/transpose.h |
| [TransData](L0/TransData.md) | Converts the format of the input tensor to the specified dstPrimaryFormat. | aclnn_kernels/transdata.h |
| [TransDataSpecial](L0/TransDataSpecial.md) | Converts the format of the input tensor to the specified dstPrimaryFormat. It is similar to TransData. | aclnn_kernels/transdata.h |
| [ReFormat](L0/ReFormat.md) | Sets the input data format to the target format when the specified format is the same as the dimension of the input x. | aclnn_kernels/transdata.h |
| [IsNullptr](L0/IsNullptr.md) | Determines whether the input pointer is null.| aclnn_kernels/op_error_check.h |

## Basic Concepts

- **Level-0 APIs** <a id="level-0"></a>

    Abbreviated as the L0 APIs. They represent the host-side APIs that call single kernels. They provide fine-grained APIs (single-kernel dispatch), the basic structures (such as the tensor definition), and public basic capabilities (such as workspace reuse and engine scheduling) for operator API development. Upper-layer applications or L2 APIs can quickly assemble L0 APIs to implement high-performance computation.

    The L0 API return values are of the Tensor type structure, such as aclTensor\*, std::tuple<aclTensor\*, aclTensor\*\>, and aclTensorList\*. The last parameter is fixed to aclOpExecutor \*executor. Both the type and name are immutable. The following is an example:

    ```cpp
    aclTensor* AddNd(aclTensor *x1, aclTensor *x2, aclOpExecutor *executor)
    ```

    The L0 API namespace is "namespace l0op", and the API name is "$\{op\_type\}$\{format\}$\{dtype\}", where $\{op\_type\} is the operator name, $\{format\} is the operator input/output data format, and $\{dtype\} is the operator input/output data type (for non-conventional input/output data types, the data type matching relationship must be included). The following is a call example:

    ```cpp
    l0op::AddNd                               //The Add operator input is computed in ND format.
    l0op::MatMulNdFp162Fp32                   //The MatMul operator input and output are both computed in ND format, and 2 represents "To", indicating fp16 input and fp32 output.
    l0op::MatMulNzFp162Fp16                   //The MatMul operator input and output are both computed in NZ format, and 2 represents "To", indicating that both input and output are fp16.
    ```

- **Level-2 APIs** <a id="level-2"></a>

    Abbreviated as the L2 APIs, they are high-level host-side encapsulation of the L0 APIs (internally, they call one or more L0 APIs to implement more flexible functions). This type of APIs provides a direct single-operator call method and hides the internal implementation logic of the operator. You can directly call the L2 APIs to invoke the operators.

    The L2 API return values are of the aclnnStatus type. They generally include the "two-phase API" for obtaining workspaceSize and executing the operator:

    ```cpp
    aclnnStatus aclnnXxxGetWorkspaceSize(const aclTensor *src, ..., aclTensor *out, ..., uint64_t *workspaceSize, aclOpExecutor **executor);
    aclnnStatus aclnnXxx(void *workspace, uint64_t workspaceSize, aclOpExecutor *executor, aclrtStream stream);
    ```

  - The last two parameters of aclnnXxxGetWorkspaceSize are fixed to \(uint64\_t \*workspaceSize, aclOpExecutor \*\*executor\). Both the name and type are immutable.
  - The parameters of the aclnnXxx API are fixed to \(void \*workspace, uint64\_t workspaceSize, aclOpExecutor \*executor, aclrtStream stream\).

    aclnnXxxGetWorkspaceSize is the first-phase API. It calculates how much workspace memory is required during this API call. After obtaining the workspaceSize required for this computation, allocate NPU memory according to workspaceSize, and then call the second-phase API aclnnXxx to execute the computation. "Xxx" represents the corresponding operator type, such as the Add operator.

    > **Note:**
    > - workspace refers to the temporary memory required by the API to complete computation on the AI processor, in addition to the input and output. workspaceSize refers to the workspace memory size.
    > - The second-phase API aclnnXxx\(...\) cannot be called repeatedly. The following call method causes an exception:
    >
    >   ```cpp
    >   aclnnXxxGetWorkspaceSize(...)
    >   aclnnXxx(...)
    >   aclnnXxx(...)
    >   ```

- **In-place Operator APIs**

    Such an operator API performs updates at the original address. During its computation, the input and output are at the same address to reduce unnecessary memory usage. The aclnn in-place operator API name is typically defined as aclnnInplaceXxxGetWorkspaceSize (first-phase API) and aclnnInplaceXxx (second-phase API).
