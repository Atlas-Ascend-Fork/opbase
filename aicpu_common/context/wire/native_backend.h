/**
 * Copyright (c) 2026 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */

// TLV 原生后端直接使用解码后的 AicpuTransNodeDefInfo 对象树，无需转换为 protobuf 对象。
// TLV 和 PB 后端实现相同的抽象接口，算子通过 NodeDef、Tensor、TensorShape 和 AttrValue 访问数据。
//
// 生命周期：包装对象背后的实现通过 shared_ptr 持有对应的 AicpuNodeDefTransport，
// 使解码后的对象树随包装对象保留。输入输出回填直接更新张量字段。
//
// 支持范围：可读写张量和属性、向属性列表追加元素，以及追加运行时整数属性。
// TLV NodeDef 不支持 AddInputs、AddOutputs、AddAttrs 或 PB 字符串的解析和序列化。
// NodeDefBuilder 的编程式构造仍使用 PB 后端。
#ifndef AICPU_CONTEXT_WIRE_NATIVE_BACKEND_H_
#define AICPU_CONTEXT_WIRE_NATIVE_BACKEND_H_

#include <memory>

#include "attr_value_impl.h"
#include "cpu_node_def.h"
#include "node_def_impl.h"
#include "tensor_impl.h"
#include "tensor_shape_impl.h"
#include "wire/aicpu_transport_info.h"

namespace aicpu {
using TransportOwner = std::shared_ptr<ge::aicpu_trans::AicpuNodeDefTransport>;

/*
 * 原生后端 NodeDef：直挂 AicpuTransNodeDefInfo（TLV 解码产物）。
 */
class NativeNodeDefImpl : public NodeDefImpl {
public:
    NativeNodeDefImpl(const TransportOwner& owner, ge::aicpu_trans::AicpuTransNodeDefInfo* node)
        : owner_(owner), node_(node)
    {}

    ~NativeNodeDefImpl() override = default;
    NativeNodeDefImpl(const NativeNodeDefImpl&) = delete;
    NativeNodeDefImpl(NativeNodeDefImpl&&) = delete;
    NativeNodeDefImpl& operator=(const NativeNodeDefImpl&) = delete;
    NativeNodeDefImpl& operator=(NativeNodeDefImpl&&) = delete;

    bool ParseFromString(const std::string& str) override;
    bool SerializeToString(std::string& str) const override;
    void SetOpType(const std::string& op) override;
    std::string GetOpType() const override;
    std::shared_ptr<Tensor> AddInputs() override;
    std::shared_ptr<Tensor> AddOutputs() override;
    bool AddAttrs(const std::string& name, const AttrValue* attr) override;
    bool AddIntAttr(const std::string& name, int64_t value) override;
    bool HasAttr(const std::string& name) const override;
    int32_t InputsSize() const override;
    int32_t OutputsSize() const override;
    std::shared_ptr<Tensor> MutableInputs(int32_t index) const override;
    std::shared_ptr<Tensor> MutableOutputs(int32_t index) const override;
    std::unordered_map<std::string, std::shared_ptr<AttrValue>> Attrs() const override;

private:
    TransportOwner owner_{nullptr};
    ge::aicpu_trans::AicpuTransNodeDefInfo* node_{nullptr};
    std::unordered_map<std::string, std::shared_ptr<AttrValue>> extra_attrs_;
};

/*
 * 原生后端 Tensor：直挂 AicpuTransTensorInfo。
 */
class NativeTensorImpl : public TensorImpl {
public:
    NativeTensorImpl(const TransportOwner& owner, ge::aicpu_trans::AicpuTransTensorInfo* node)
        : owner_(owner), node_(node)
    {}

    ~NativeTensorImpl() override = default;
    NativeTensorImpl(const NativeTensorImpl&) = delete;
    NativeTensorImpl(NativeTensorImpl&&) = delete;
    NativeTensorImpl& operator=(const NativeTensorImpl&) = delete;
    NativeTensorImpl& operator=(NativeTensorImpl&&) = delete;

    bool SetTensorShape(const TensorShape* shape) override;
    std::shared_ptr<TensorShape> GetTensorShape() const override;
    void SetDataType(DataType type) override;
    DataType GetDataType() const override;
    void SetData(void* addr) override;
    void* GetData() const override;
    void SetDataSize(uint64_t size) override;
    uint64_t GetDataSize() const override;
    std::string GetName() const override;
    void SetName(const std::string& name) override;
    int64_t CalcDataSizeByShape() const override;
    int64_t NumElements() const override;

private:
    TransportOwner owner_{nullptr};
    ge::aicpu_trans::AicpuTransTensorInfo* node_{nullptr};
};

/*
 * 原生后端 TensorShape：直挂 AicpuTransTensorShapeInfo（只读访问 + 整值 Set）。
 */
class NativeTensorShapeImpl : public TensorShapeImpl {
public:
    NativeTensorShapeImpl(const TransportOwner& owner, const ge::aicpu_trans::AicpuTransTensorShapeInfo* node)
        : owner_(owner), node_(node)
    {}

    ~NativeTensorShapeImpl() override = default;
    NativeTensorShapeImpl(const NativeTensorShapeImpl&) = delete;
    NativeTensorShapeImpl(NativeTensorShapeImpl&&) = delete;
    NativeTensorShapeImpl& operator=(const NativeTensorShapeImpl&) = delete;
    NativeTensorShapeImpl& operator=(NativeTensorShapeImpl&&) = delete;

    void SetFormat(Format format) override;
    Format GetFormat() const override;
    bool GetUnknownRank() const override;
    void SetUnknownRank(bool unknown_rank) override;
    void SetDimSizes(const std::vector<int64_t>& dims) override;
    std::vector<int64_t> GetDimSizes() const override;
    int64_t GetDimSize(int32_t index) const override;
    int32_t GetDims() const override;
    int64_t NumElements() const override;

private:
    TransportOwner owner_{nullptr};
    const ge::aicpu_trans::AicpuTransTensorShapeInfo* node_{nullptr};
};

/*
 * 原生后端 AttrValue：直挂 AicpuTransAttrValueInfo（oneof 分支读 + 整值 Set）。
 */
class NativeAttrValueImpl : public AttrValueImpl {
public:
    NativeAttrValueImpl(const TransportOwner& owner, const ge::aicpu_trans::AicpuTransAttrValueInfo* node)
        : owner_(owner), node_(node)
    {}

    ~NativeAttrValueImpl() override = default;
    NativeAttrValueImpl(const NativeAttrValueImpl&) = delete;
    NativeAttrValueImpl(NativeAttrValueImpl&&) = delete;
    NativeAttrValueImpl& operator=(const NativeAttrValueImpl&) = delete;
    NativeAttrValueImpl& operator=(NativeAttrValueImpl&&) = delete;

    std::string GetString() const override;
    std::vector<std::string> GetListString() const override;
    void AddListString(const std::string& str) override;
    int32_t ListStringSize() const override;
    void SetString(const std::string& byte) override;
    void SetListString(const std::vector<std::string>& bytes) override;
    int64_t GetInt() const override;
    std::vector<int64_t> GetListInt() const override;
    std::vector<std::vector<int64_t>> GetListListInt() const override;
    void AddListInt(int64_t i) override;
    int32_t ListIntSize() const override;
    void SetInt(int64_t i) override;
    void SetListInt(const std::vector<int64_t>& list) override;
    void SetListListInt(const std::vector<std::vector<int64_t>>& list) override;
    float GetFloat() const override;
    std::vector<float> GetListFloat() const override;
    void AddListFloat(float f) override;
    int32_t ListFloatSize() const override;
    void SetFloat(float f) override;
    void SetListFloat(const std::vector<float>& list) override;
    bool GetBool() const override;
    std::vector<bool> GetListBool() const override;
    void AddListBool(bool b) override;
    int32_t ListBoolSize() const override;
    void SetBool(bool b) override;
    void SetListBool(const std::vector<bool>& list) override;
    DataType GetDataType() const override;
    std::vector<DataType> GetListDataType() const override;
    void AddListDataType(DataType type) override;
    int32_t ListDataTypeSize() const override;
    void SetDataType(DataType type) override;
    void SetListDataType(const std::vector<DataType>& list) override;
    bool SetTensorShape(const TensorShape* shape) override;
    uint32_t SetListTensorShape(const std::vector<TensorShape*>& list) override;
    std::shared_ptr<TensorShape> AddListTensorShape() override;
    std::shared_ptr<TensorShape> GetTensorShape() const override;
    std::vector<TensorShape> GetListTensorShape() const override;
    int32_t ListTensorShapeSize() const override;
    bool SetTensor(const Tensor* tensor) override;
    uint32_t SetListTensor(const std::vector<Tensor*>& list) override;
    std::shared_ptr<Tensor> AddListTensor() override;
    std::shared_ptr<Tensor> GetTensor() const override;
    std::vector<Tensor> GetListTensor() const override;
    int32_t ListTensorSize() const override;

private:
    TransportOwner owner_{nullptr};
    const ge::aicpu_trans::AicpuTransAttrValueInfo* node_{nullptr};
};

/*
 * 解码 + 直挂工厂：TLV 载荷 → 树 → TreeImpl-backed NodeDef（无 proto 物化）。
 */
std::shared_ptr<NodeDef> CreateTlvNodeDef(const uint8_t* data, const size_t size);

} // namespace aicpu
#endif // AICPU_CONTEXT_WIRE_NATIVE_BACKEND_H_
