# Reserved APIs

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:29:23.579Z pushedAt=2026-12-01T08:17:17.246Z nl=2 -->

The APIs described in this section are reserved and may be changed or deprecated in the future. Therefore, you are not advised to pay attention to or use these APIs.

**Table 1** API list

| API | Function |
| --- | --- |
| InitTensor(const int64_t \*viewDims, uint64_t viewDimsNum, aclDataType dataType, const int64_t \*stride, int64_t offset, aclFormat format, const int64_t \*storageDims, uint64_t storageDimsNum, void \*tensorDataAddr) | Resets the attributes of an `aclTensor`. |
| ToString(op::DataType dataType) | Obtains the string representation of a data type. |
| TypeSize(DataType dataType) | Returns the bit width of the specified data type. |
| ToContiguousStrides(const op::Shape &shape, op::Strides &strides) | Infers the stride information of a contiguous tensor from the given shape. |
| aclStorage() | Constructs an instance of `aclStorage`. `aclStorage` is used to describe a block of on-chip memory. |
| aclStorage(void *addr) | Constructs an instance of `aclStorage`. `aclStorage` is used to describe a block of on-chip memory. |
| aclStorage(bool fromWorkspace) | Constructs an instance of `aclStorage`. `aclStorage` is used to describe a block of on-chip memory. |
| aclStorage(void *addr, bool fromWorkspace) | Constructs an instance of `aclStorage`. `aclStorage` is used to describe a block of on-chip memory. |
| GetAddr() | Obtains the pointer to the on-chip memory address represented by `Storage`. |
| SetAddr(void *addr) | Sets the pointer to the on-chip memory address represented by `Storage`. |
| SetWorkspaceOffset(uint64_t offset) | Sets the offset of the valid data within the device memory when `Storage` represents a workspace. |
| GetWorkspaceOffset() | Obtains the offset of the valid data within the device memory when `Storage` represents a workspace block. |
| SetFromWorkspace(bool fromWorkspace) | aclStorage::SetFromWorkspace. Sets whether Storage represents a workspace. |
| SetFromWorkspace(bool from_workspace) | aclTensor::SetFromWorkspace. Sets whether aclTensor represents a workspace. |
| IsFromWorkspace() | Checks if `Storage` represents a workspace block. |
| SetExtend(void *extend) | Sets the content of the `Extend` member variable. |
| GetExtend() | Obtains the content of the `Extend` member variable. |
| SetStorageOffset(int64_t offset) | Sets the offset of the valid data of `Storage` in the pointed-to device storage memory. |
| GetStorageOffset() | Obtains the offset of the valid data of `Storage` in the pointed-to device storage memory. |
| aclArray() | Constructs an instance of `aclArray`. `aclArray` is used to describe a host-side array. |
| Size() | Obtains the size of an `aclArray`. |
| GetData() | Obtains the pointer to the data area of an `aclArray`. |
| ToString() | Returns the string form of `aclArray` data. |
| aclArray(const T *value, uint64_t size) | Constructs an instance of `aclArray`. `aclArray` is used to describe a host-side array. |
| aclTensor(aclTensor &&other) | Forbids this type of constructor of aclTensor. |
| GetTensor() | Obtains the gert::Tensor stored in aclTensor. |
| GetStorageAddr() | Obtains the pointer to the on-chip memory addressed by `aclStorage` inside an `aclTensor`. |
| GetStorage() | Obtains `aclStorage` inside an `aclTensor`. |
| GetViewOffset() | Obtains `ViewOffset` of an `aclTensor`. |
| SetStorageAddr(void *addr) | Sets the pointer to the on-chip memory addressed by `aclStorage` inside an `aclTensor`. |
| SetViewOffset(int64_t offset) | Sets `ViewOffset` of an `aclTensor`. |
| GetPlacement() | Obtains the type of an `aclTensor`, for example, a device-side tensor or a host-side tensor. |
| aclTensor(const int64_t \*viewDims, uint64_t viewDimsNum, aclDataType dataType, const int64_t \*stride, int64_t offset, const aclFormat format, const int64_t \*storageDims, uint64_t storageDimsNum, void \*tensorDataAddr) | Describes a tensor (device-side or host-side tensor). It can describe attributes such as the shape, data type, and format and record data location. |
| aclTensor(op::DataType dataType, op::Format storageFormat, op::Format originFormat) | Describes a tensor (device-side or host-side tensor). It can describe attributes such as the shape, data type, and format and record data location. |
| aclTensor(const op::Shape &shape, op::DataType dataType, op::Format format, void *tensorDataAddr) | Describes a tensor (device-side or host-side tensor). It can describe attributes such as the shape, data type, and format and record data location. |
| aclTensor(const op::Shape &storageShape, const op::Shape &originShape, op::DataType dataType, op::Format storageFormat, op::Format originFormat, void *tensorDataAddr) | Describes a tensor (device-side or host-side tensor). It can describe attributes such as the shape, data type, and format and record data location. |
| aclTensor(const op::Shape &shape, op::DataType dataType, op::Format format) | Describes a tensor (device-side or host-side tensor). It can describe attributes such as the shape, data type, and format and record data location. |
| aclTensor(const op::Shape &storageShape, const op::Shape &originShape, op::DataType dataType, op::Format storageFormat, op::Format originFormat) | Describes a tensor (device-side or host-side tensor). It can describe attributes such as the shape, data type, and format and record data location. |
| aclTensor(const aclTensor &other, const op::Shape &shape, int64_t offset) | Describes a tensor (device-side or host-side tensor). It can describe attributes such as the shape, data type, and format and record data location. |
| aclTensor(const aclIntArray *value, op::DataType dataType) | Describes a tensor (device-side or host-side tensor). It can describe attributes such as the shape, data type, and format and record data location. |
| aclTensor(const aclBoolArray *value, op::DataType dataType) | Describes a tensor (device-side or host-side tensor). It can describe attributes such as the shape, data type, and format and record data location. |
| aclTensor(const aclFloatArray *value, op::DataType dataType) | Describes a tensor (device-side or host-side tensor). It can describe attributes such as the shape, data type, and format and record data location. |
| aclTensor(const aclFp16Array *value, op::DataType dataType) | Describes a tensor (device-side or host-side tensor). It can describe attributes such as the shape, data type, and format and record data location. |
| aclTensor(const aclBf16Array *value, op::DataType dataType) | Describes a tensor (device-side or host-side tensor). It can describe attributes such as the shape, data type, and format and record data location. |
| aclTensor() | Describes a tensor (device-side or host-side tensor). It can describe attributes such as the shape, data type, and format and record data location. |
| aclTensor(const T *value, uint64_t size, op::DataType dataType) | Describes a tensor (device-side or host-side tensor). It can describe attributes such as the shape, data type, and format and record data location. |
| aclTensor(const aclScalar *value, op::DataType dataType) | Describes a tensor (device-side or host-side tensor). It can describe attributes such as the shape, data type, and format and record data location. |
| SetFloat8E5M2Data(const op::Float8E5M2 \*value, uint64_t size, op::DataType dataType) | Sets the float8_e5m2 data in aclTensor. |
| SetFloat8E4M3FNData(const op::Float8E4M3FN \*value, uint64_t size, op::DataType dataType) | Sets the float8_e4m3fn data in aclTensor. |
| SetFloat8E8M0Data(const op::Float8E8M0 \*value, uint64_t size, op::DataType dataType) | Sets the float8_e8m0 data in aclTensor. |
| SetFloat6E3M2Data(const op::Float6E3M2 \*value, uint64_t size, op::DataType dataType) | Sets the float6_e3m2 data in aclTensor. |
| SetFloat6E2M3Data(const op::Float6E2M3 \*value, uint64_t size, op::DataType dataType) | Sets the float6_e2m3 data in aclTensor. |
| SetFloat4E2M1Data(const op::Float4E2M1 \*value, uint64_t size, op::DataType dataType) | Sets the float4_e2m1 data in aclTensor. |
| SetFloat4E1M2Data(const op::Float4E1M2 \*value, uint64_t size, op::DataType dataType) | Sets the float4_e1m2 data in aclTensor. |
| SetHiFloat4Data(const op::HiFloat4 \*value, uint64_t size, op::DataType dataType) | Sets the hifloat4 data in aclTensor. |
| SetHiFloat8Data(const op::HiFloat8 \*value, uint64_t size, op::DataType dataType) | Sets the hifloat8 data in aclTensor. |
| IsView() | Checks if an `aclTensor` is a view tensor. |
| SetView(bool is_view) | Sets whether an `aclTensor` is a view tensor. |
| aclTensorList(const aclTensor \*const \*tensors, uint64_t size) | Constructs an instance of `aclTensorList`. `aclTensorList` is an array of `aclTensor` instances. |
| aclTensorList() | Constructs an instance of `aclTensorList`. `aclTensorList` is an array of `aclTensor` instances. |
| aclScalar(const void *data, op::DataType dataType) | Constructs an instance of `aclScalar`. `aclScalar` is a scalar value. |
| aclScalar() | Constructs an instance of `aclScalar`. `aclScalar` is a scalar value. |
| ToFloat() | Converts the scalar stored in an `aclScalar` to a `float` value. |
| ToDouble() | Converts the scalar stored in an `aclScalar` to a `double` value. |
| ToBool() | Converts the scalar stored in an `aclScalar` to a `bool` value. |
| ToInt8() | Converts the scalar stored in aclScalar to the specified data type int8_t. |
| ToInt16() | Converts the scalar stored in aclScalar to the specified data type int16_t. |
| ToInt32() | Converts the scalar stored in aclScalar to the specified data type int32_t. |
| ToInt64() | Converts the scalar stored in aclScalar to the specified data type int64_t. |
| ToUint8() | Converts the scalar stored in aclScalar to the specified data type uint8_t. |
| ToUint16() | Converts the scalar stored in aclScalar to the specified data type uint16_t. |
| ToUint32() | Converts the scalar stored in aclScalar to the specified data type uint32_t. |
| ToUint64() | Converts the scalar stored in aclScalar to the specified data type uint64_t. |
| ToFp16() | Converts the scalar stored in an `aclScalar` to a `float16` value. |
| ToBf16() | Converts the scalar stored in an `aclScalar` to a `bfloat16` value. |
| ToFloat8E5M2() | Converts the scalar stored in aclScalar to the specified data type float8_e5m2. |
| ToFloat8E4M3FN() | Converts the scalar stored in aclScalar to the specified data type float8_e4m3fn. |
| ToFloat8E8M0() | Converts the scalar stored in aclScalar to the specified data type float8_e8m0. |
| ToFloat6E3M2() | Converts the scalar stored in aclScalar to the specified data type float6_e3m2. |
| ToFloat6E2M3() | Converts the scalar stored in aclScalar to the specified data type float6_e2m3. |
| ToFloat4E2M1() | Converts the scalar stored in aclScalar to the specified data type float4_e2m1. |
| ToFloat4E1M2() | Converts the scalar stored in aclScalar to the specified data type float4_e1m2. |
| ToHiFloat4() | Converts the scalar stored in aclScalar to the specified data type hifloat4. |
| ToHiFloat8() | Converts the scalar stored in aclScalar to the specified data type hifloat8. |
| ToComplex64() | Converts the scalar stored in an `aclScalar` to a `complex64` value. |
| ToComplex128() | Converts the scalar stored in an `aclScalar` to a `complex128` value. |
| aclScalar(int32_t value) | Initializes an aclScalar object specified as int32_t. |
| aclScalar(int64_t value) | Initializes an aclScalar object specified as int64_t. |
| aclScalar(int16_t value) | Initializes an aclScalar object specified as int16_t. |
| aclScalar(int8_t value) | Initializes an aclScalar object specified as int8_t. |
| aclScalar(uint32_t value) | Initializes an aclScalar object specified as uint32_t. |
| aclScalar(uint64_t value) | Initializes an aclScalar object specified as uint64_t. |
| aclScalar(uint16_t value) | Initializes an aclScalar object specified as uint16_t. |
| aclScalar(uint8_t value) | Initializes an aclScalar object specified as uint8_t. |
| aclScalar(float value) | Initializes an `aclScalar`  specified as float. |
| aclScalar(double value) | Initializes an `aclScalar` specified as double. |
| aclScalar(op::fp16_t value) | Initializes an `aclScalar` specified as float16. |
| aclScalar(op::bfloat16 value) | Initializes an `aclScalar` specified as bfloat16. |
| aclScalar(bool value) | Initializes an `aclScalar` specified as bool. |
| aclScalar(op::Float8E5M2 value) | Initializes an aclScalar object specified as float8_e5m2. |
| aclScalar(op::Float8E4M3FN value) | Initializes an aclScalar object specified as float8_e4m3fn. |
| aclScalar(op::Float8E8M0 value) | Initializes an aclScalar object specified as float8_e8m0. |
| aclScalar(op::Float6E3M2 value) | Initializes an aclScalar object specified as float6_e3m2. |
| aclScalar(op::Float6E2M3 value) | Initializes an aclScalar object specified as float6_e2m3. |
| aclScalar(op::Float4E2M1 value) | Initializes an aclScalar object specified as float4_e2m1. |
| aclScalar(op::Float4E1M2 value) | Initializes an aclScalar object specified as float4_e1m2. |
| aclScalar(op::HiFloat4 value) | Initializes an aclScalar object specified as hifloat4. |
| aclScalar(op::HiFloat8 value) | Initializes an aclScalar object specified as hifloat8. |
| To() | Converts the scalar stored in an `aclScalar` to the data type `T`. |
| ToStr() | Generates a string that describes an `aclScalar`. |
| BFloat16() | Converts the scalar stored in an `aclScalar` to a `bfloat16` value. |
| v_t() | Default constructor of the internal union v_t of aclScalar. |
| aclScalarList(const aclScalar \*const \*scalars, uint64_t size) | Constructs an instance of `aclScalarList`. `aclScalarList` is an array of `aclScalar` instances. |
| aclScalarList() | Constructs an instance of `aclScalarList`. `aclScalarList` is an array of `aclScalar` instances. |
| ToString(const aclTensor* t) | Generates a string describing an `aclTensor`. It is a printing function. |
| ToString(const aclTensorList* t) | Generates a string describing an `aclTensorList`. It is a printing function. |
| ToString(const aclIntArray* t) | Generates a string describing an `aclIntArray`. It is a printing function. |
| ToString(const aclBoolArray* t) | Generates a string describing an `aclBoolArray`. It is a printing function. |
| ToString(const aclFloatArray* t) | Generates a string describing an `aclFloatArray`. It is a printing function. |
| ToString(const aclFp16Array* t) | Generates a string describing an `aclFp16Array`. It is a printing function. |
| ToString(const aclBf16Array* t) | Generates a string describing an `aclBf16Array`. It is a printing function. |
| ToString(const aclScalar* t) | Generates a string describing an `aclScalar`. It is a printing function. |
| ToString(const aclScalarList* t) | Generates a string describing an `aclScalarList`. It is a printing function. |
| ToString(const aclTensor& t) | Generates a string describing an `aclTensor&`. It is a printing function. |
| ToString(const aclTensorList& t) | Generates a string describing an `aclTensorList&`. It is a printing function. |
| ToString(const aclIntArray& t) | Generates a string describing an `aclIntArray&`. It is a printing function. |
| ToString(const aclBoolArray& t) | Generates a string describing an `aclBoolArray&`. It is a printing function. |
| ToString(const aclFloatArray& t) | Generates a string describing an `aclFloatArray&`. It is a printing function. |
| ToString(const aclFp16Array& t) | Generates a string describing an `aclFp16Array&`. It is a printing function. |
| ToString(const aclBf16Array& t) | Generates a string describing an `aclBf16Array&`. It is a printing function. |
| ToString(const aclScalar& t) | Generates a string describing an `aclScalar&`. It is a printing function. |
| ToString(const aclScalarList& t) | Generates a string describing an `aclScalarList&`. It is a printing function. |
| ToString(aclDataType dataType) | Generates a string describing an `aclDataType`. It is a printing function. |
