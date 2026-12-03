# Reserved APIs

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:52:51.236Z pushedAt=2026-12-01T08:17:17.771Z nl=2 -->

This section lists the APIs that are not publicly committed, describing the name and function of each API. These APIs may change or be deprecated later. They are not recommended for use and require no attention.

**Table 1** API list

| API | Function |
| --- | --- |
| GetTid() | Obtains the current thread ID. |
| GetSafeStr(T name) | Safely obtains a string pointer. Supports const char\*, char\*, and std::string types. |
| GetOpInfo(const std::string\& str) | Obtains the operator information string. |
| GetOpInfo(const char\* str) | Obtains the operator information string with null pointer protection. |
| IsContextType\<T\>() | Determines whether template type T is a Context type. |
| GetOpInfo(T context) | Obtains the operator type and name information from TilingContext or InferShapeContext. |
| DLOG_DEBUG | DEBUG-level log constant with a value of 0. |
| DLOG_INFO | INFO-level log constant with a value of 1. |
| DLOG_WARN | WARN-level log constant with a value of 2. |
| DLOG_ERROR | ERROR-level log constant with a value of 3. |
| OP_MODULE_ID | Operator module ID constant with a value of 63. |
| CheckLogLevel(int32_t moduleId, int32_t logLevel) | Log level check function. Determines whether the log level of the specified module is enabled. Returns 1 if enabled. |
| DlogRecord(int32_t moduleId, int32_t level, const char\* fmt, ...) | Log recording function. Records logs by module ID and level. |
| OP_LOGE_LIBOPAPI_REPORT(opName, fmt, ...) | Low-level log reporting macro. Records ERROR-level logs. |
| OP_LOGE_WITHOUT_REPORT(opName, ...) | Log macro that records logs only without reporting errors. |
| OpLogSub(moduleId, level, opInfo, fmt, ...) | Log recording macro for the specified module and level. |
| OpLogErrSub(moduleId, level, opInfo, fmt, ...) | Error log recording macro for the specified module and level. |
| D_OP_LOGI(opName, fmt, ...) | INFO-level log debugging macro. |
| D_OP_LOGW(opName, fmt, ...) | WARN-level log debugging macro. |
| D_OP_LOGE(opName, fmt, ...) | ERROR-level log debugging macro. |
| D_OP_LOGD(opName, fmt, ...) | DEBUG-level log debugging macro. |
| unlikely(x) | Compiler branch prediction optimization macro. Marks x as a low-probability branch. |
| likely(x) | Compiler branch prediction optimization macro. Marks x as a high-probability branch. |
| ToString(ge::DataType type) | Obtains the string representation corresponding to DataType. |
| ToString(ge::Format format) | Obtains the string representation corresponding to Format. |
| ToString(const gert::Shape\& shape) | Obtains the string representation corresponding to Shape. |
| ToString(const std::vector\<const gert::Shape\*\>\& v) | Obtains the string representation corresponding to a list of Shape pointers. |
| ViewErrorCode | Error code enumeration. Used for error reporting in use cases such as InferShape. |
| LastPow2(uint64_t n) | Obtains the largest power of 2 not exceeding n. |
| MurmurHash(const void \*src, uint32_t srcLen, uint32_t seed) | Murmur hash algorithm. Used to compute the hash value of data. |
| SplitResult | Equal-split result struct. Contains splitCount, splitFactor, and splitTailFactor. |
| SplitIntoEqualByParts(int64_t splitLen, int32_t parts, SplitResult\& splitResult) | Splits splitLen into parts equal parts. Returns the size of each part. |
| SplitIntoEqualByFactor(int64_t splitLen, int32_t factor, SplitResult\& splitResult) | Splits splitLen equally by the specified factor. Returns the number of parts. |
| GetValueToInteger\<T1, T2\>(const gert::Tensor \*constTensor, T2 \&value) | Reads integer type data from a const Tensor. |
| GetConstInt\<ContextType, T\>(const ContextType \*context, int64_t inputIdx, T \&value) | Obtains the constant integer value of the specified input from InferShapeContext or TilingContext. |
| GetValueToShape\<T\>(const gert::Tensor \*constTensor, gert::Shape \&shape) | Reads an integer array from a const Tensor into Shape. |
| GetConstIntToShape\<ContextType\>(const ContextType \*context, int64_t inputIdx, gert::Shape \&shape) | Obtains the constant integer of the specified input from InferShapeContext or TilingContext and writes it into Shape. |
| IsRegbaseSocVersion(const gert::TilingParseContext\* context) | Determines whether the current platform is a Regbase SoC version. |
| IsRegbaseSocVersion(const gert::TilingContext\* context) | Determines whether the current platform is a Regbase SoC version. |
| EnsureNotScalar(const gert::Shape\& inShape) | Ensures that Shape is not a scalar. Returns a one-dimensional Shape if it is a scalar. |
| AiCoreParams | AI Core parameter struct. Contains ubSize, numBlocks, aicNum, l1Size, l0aSize, l0bSize, and l0cSize. |
| CompileInfoCommon | Compilation information common struct. Contains platform information such as aivNum, aicNum, ubSize, and l1Size. |
| TilingBaseClass(gert::TilingContext\* context) | Tiling base class constructor. Receives TilingContext. |
| DoTiling() | Tiling execution framework entry. Sequentially calls each Tiling phase. |
| Reset(gert::TilingContext\* context) | Resets the context member of TilingBaseClass. |
| IsCapable() | Pure virtual function. Determines whether the current class supports the Tiling of this operator. |
| GetPlatformInfo() | Pure virtual function. Obtains platform information such as CoreNum and UB/L1/L0C resource sizes. |
| GetShapeAttrsInfo() | Pure virtual function. Obtains INPUT/OUTPUT/ATTR information. |
| DoOpTiling() | Pure virtual function. Computes the data-split TilingData. |
| DoLibApiTiling() | Pure virtual function. Computes the TilingData of the high-level API. |
| GetTilingKey() | Pure virtual function. Computes the TilingKey. |
| GetWorkspaceSize() | Pure virtual function. Computes the Workspace size. |
| PostTiling() | Pure virtual function. Saves the Tiling data. |
| DumpTilingInfo() | Prints the Tiling data information. |
| DefaultTilingInfoDump() | Default implementation for printing Tiling data. |
| CalcTschBlockDim(uint32_t sliceNum, uint32_t aicCoreNum, uint32_t aivCoreNum) | Computes BlockDim in the tsch use case. |
| GetShapeDebugStr\<T\>(const T\& shape) | Obtains the debug string of Shape. |
| GetTensorDebugStr(const gert::StorageShape\* shape, const gert::CompileTimeTensorDesc\* tensor) | Obtains the debug string of Tensor. Contains dtype, shape, and format information. |
| GetTilingContextDebugStr() | Obtains the debug strings of all input and output Tensors in TilingContext. |
| GetTilingDataDebugStr() | Obtains the debug string of TilingData. |
| bfloat16 | bfloat16 data type struct. Supports conversion and arithmetic operations with types such as float and double. |
| fp16_t | fp16 half-precision floating-point data type struct. Supports conversion and arithmetic operations with types such as float and int. |
| castTraitB162B32 | CastTrait constant configuration from B16 to B32. |
| castTraitB322B16 | CastTrait constant configuration from B32 to B16. |
| castTraitB322Int32 | CastTrait constant configuration from B32 to Int32. |
| castTraitB322Int16 | CastTrait constant configuration from B32 to Int16. |
| castTraitB162Int8 | CastTrait constant configuration from B16 to Int8. |
| LoadOneTensorForDtypeT\<T\>(\_\_local_mem\_\_ T \*input, MicroAPI::RegTensor\<float\> \&dst, MicroAPI::MaskReg \&preg, uint32_t offset) | Loads an aligned Tensor from UB into float32 registers. |
| LoadTwoTensorForDtypeT\<T\>(\_\_local_mem\_\_ T \*src1, \_\_local_mem\_\_ T \*src2, MicroAPI::RegTensor\<float\> \&dst1, MicroAPI::RegTensor\<float\> \&dst2, MicroAPI::MaskReg \&dst1Preg, MicroAPI::MaskReg \&dst2Preg, uint32_t src1Offset, uint32_t src2Offset) | Loads two aligned Tensors from UB into float32 registers. |
| StoreOneTensorForDtypeT\<T\>(\_\_local_mem\_\_ T \*output, MicroAPI::RegTensor\<float\> \&src, MicroAPI::MaskReg \&preg, uint32_t offset) | Stores float32 register data to UB. Supports bfloat16/float16/float32/int32/int16/int8/uint8 type output. |
| LoadUnAlignOneTensor\<T\>(\_\_local_mem\_\_ T \*&input, MicroAPI::RegTensor\<float\> \&dst, MicroAPI::UnalignReg \&uSrc, MicroAPI::MaskReg \&preg, uint32_t postUpdateStride) | Loads an unaligned Tensor from UB into float32 registers. |
| StoreUnAlignOneTensor\<T\>(\_\_local_mem\_\_ T \*&output, MicroAPI::RegTensor\<float\> \&src, MicroAPI::UnalignReg \&uValue, MicroAPI::MaskReg \&preg, uint32_t postUpdateStride) | Stores float32 register data to UB in an unaligned manner. |
| CeilDiv\<T\>(T a, T b) | Kernel-side round-up division. |
| FloorDiv\<T\>(T a, T b) | Kernel-side round-down division. |
| CeilAlign\<T\>(T a, T b) | Kernel-side round-up alignment. |
| FloorAlign\<T\>(T a, T b) | Kernel-side round-down alignment. |
| GetUbBlockSize() | Obtains the UB block unit size (32 bytes) on the kernel side. |
| GetVRegSize() | Obtains the vector register size on the kernel side. |
| aclOpExecutor | acl operator executor struct type. |
| aclTensor | acl tensor struct type. |
| aclScalar | acl scalar struct type. |
| aclTensorList | acl tensor list struct type. |
| \_aclCreateTensor | Function pointer type of the aclCreateTensor API. |
| \_aclCreateScalar | Function pointer type of the aclCreateScalar API. |
| \_aclCreateIntArray | Function pointer type of the aclCreateIntArray API. |
| \_aclCreateFloatArray | Function pointer type of the aclCreateFloatArray API. |
| \_aclCreateBoolArray | Function pointer type of the aclCreateBoolArray API. |
| \_aclCreateTensorList | Function pointer type of the aclCreateTensorList API. |
| \_aclDestroyTensor | Function pointer type of the aclDestroyTensor API. |
| \_aclDestroyScalar | Function pointer type of the aclDestroyScalar API. |
| \_aclDestroyIntArray | Function pointer type of the aclDestroyIntArray API. |
| \_aclDestroyFloatArray | Function pointer type of the aclDestroyFloatArray API. |
| \_aclDestroyBoolArray | Function pointer type of the aclDestroyBoolArray API. |
| \_aclDestroyTensorList | Function pointer type of the aclDestroyTensorList API. |
| ResetCacheThreadLocal | Function pointer type of the ResetCacheThreadLocal API. |
| GET\_OP\_API\_FUNC(apiName) | Obtains the function address of the specified acl operator API and converts it to the corresponding function pointer type. |
| index\_sequence\<Is...\> | Compile-time index sequence struct template. |
| make\_index\_sequence\_helper\<N, Is...\> | Compile-time index sequence generation helper struct template. |
| make\_index\_sequence\<N\> | Alias template for generating a compile-time index sequence. |
| GetOpApiLibName() | Obtains the name of the built-in opapi operator library. |
| GetCustOpApiLibName() | Obtains the name of the custom operator opapi library. |
| GetOpApiFuncAddrInLib(void \*handler, const char \*libName, const char \*apiName) | Looks up the function address by symbol name from the specified dynamic library. |
| GetOpApiLibHandler(const char \*libName) | Loads the specified dynamic library and returns the handle. |
| GetAclnnAddrByApiName(const char \*apiName) | Traverses the opapi domain library to look up the function address. |
| GetOpApiFuncAddr(const char \*apiName) | Sequentially looks up the function address from the cust\_opapi library, the opapi library, and the domain library. |
| GetConvertType(const gert::Tensor \*ge\_tensor) | Converts GE data types to acl data types. |
| ConvertType(const gert::Tensor \*ge\_tensor) | Converts a GE tensor to an acl tensor. |
| ConvertType(std::vector\<const gert::Tensor \*\>\& ge\_tensorList) | Converts a GE tensor list to an acl TensorList. |
| ConvertType(T value) | Generic type conversion template. Returns non-Tensor types as-is. |
| ConvertScalarType(T value) | Converts a scalar to an acl scalar. |
| Release(aclTensor \*p) | Releases an acl tensor. |
| Release(aclScalar \*p) | Releases an acl scalar. |
| Release(aclTensorList \*p) | Releases an acl TensorList. |
| Release(T value) | Generic type release template. Does not apply to non-acl types. |
| CallRelease(Tuple t, index\_sequence) | Expands the tuple and calls Release on each element to release resources. |
| ReleaseConvertTypes(Tuple \&t) | Releases all conversion results in the tuple. |
| ConvertTypes(Ts\&... args) | Converts multiple ge type parameters to acl types and packs them into a tuple. |
| call(Function f, Tuple t, index\_sequence) | Expands the tuple parameters and calls the target function. |
| call(Function f, Tuple t) | Expands the tuple parameters and calls the target function. |
| ConvertToOpApiFunc(params, opApiAddr, index\_sequence) | Converts the function address to a function pointer matching the parameter types. |
| ConvertToOpApiFunc(params, opApiAddr) | Converts the function address to a function pointer matching the parameter types. |
| OpApiAnyValueDeleter | Generic parameter resource destruction function pointer type. |
| OpApiAnyValue | Generic parameter container struct. Saves the parameter pointer and its deleter. |
| OpApiFunc2Stage | Two-phase Launch function pointer type. |
| OpApiParams | Two-phase execution parameter struct. Encapsulates the converted parameter list, the operator executor, and the Launch function. |
| Collect(aclTensor \*p, std::vector\<OpApiAnyValue\>\& params) | Collects the acl Tensor parameter and its deleter into the parameter list. |
| Collect(aclScalar \*p, std::vector\<OpApiAnyValue\>\& params) | Collects the acl Scalar parameter and its deleter into the parameter list. |
| Collect(aclIntArray \*p, std::vector\<OpApiAnyValue\>\& params) | Collects the acl IntArray parameter and its deleter into the parameter list. |
| Collect(aclBoolArray \*p, std::vector\<OpApiAnyValue\>\& params) | Collects the acl BoolArray parameter and its deleter into the parameter list. |
| Collect(aclTensorList \*p, std::vector\<OpApiAnyValue\>\& params) | Collects the acl TensorList parameter and its deleter into the parameter list. |
| Collect(T value, std::vector\<OpApiAnyValue\>\& params) | Generic parameter collection template. Does not apply to non-acl types. |
| CallCollect(Tuple t, index\_sequence, std::vector\<OpApiAnyValue\>\& params) | Expands the tuple and calls Collect on each element to collect parameters. |
| CollectConvertedTypes(Tuple \&t, std::vector\<OpApiAnyValue\>\& params) | Collects all converted parameters in the tuple and their deleters. |
