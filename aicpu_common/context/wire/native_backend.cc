/**
 * Copyright (c) 2026 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */
#include "wire/native_backend.h"

#include <utility>

#include "cpu_kernel_utils.h"
#include "cpu_node_def.h"
#include "cpu_types.h"
#include "log.h"

namespace aicpu {
namespace {
using ge::aicpu_trans::AicpuTransArrayValueInfo;
using ge::aicpu_trans::AicpuTransAttrEntryInfo;
using ge::aicpu_trans::AicpuTransAttrValueInfo;
using ge::aicpu_trans::AicpuTransListListIntInfo;
using ge::aicpu_trans::AicpuTransStatus;
using ge::aicpu_trans::AicpuTransTensorInfo;
using ge::aicpu_trans::AicpuTransTensorShapeInfo;

/*
 * owner 由本后端独占创建、解码完成后仅字段级访问；树只读访问器返回 const 指针，
 * io 回填与整值 Set 需要可变访问——const_cast 在"独占所有权 + 无共享"前提下安全。
 */
AicpuTransTensorInfo* MutableTensor(const AicpuTransTensorInfo* node)
{
    return const_cast<AicpuTransTensorInfo*>(node);
}

AicpuTransAttrValueInfo* MutableAttrValue(const AicpuTransAttrValueInfo* node)
{
    return const_cast<AicpuTransAttrValueInfo*>(node);
}

AicpuTransTensorShapeInfo* MutableShape(const AicpuTransTensorShapeInfo* node)
{
    return const_cast<AicpuTransTensorShapeInfo*>(node);
}

int64_t DimsProduct(const std::vector<int64_t>& dims)
{
    int64_t num_elements = 1;
    for (const int64_t dim : dims) {
        if (dim < 0) {
            return -1;
        }
        KERNEL_CHECK_ASSIGN_64S_MULTI(num_elements, dim, num_elements, -1);
    }
    return num_elements;
}

AicpuTransTensorShapeInfo BuildShapeFromWrapper(const TensorShape* shape)
{
    AicpuTransTensorShapeInfo tree_shape;
    tree_shape.SetDims(shape->GetDimSizes());
    tree_shape.SetDataFormat(static_cast<int32_t>(shape->GetFormat()));
    tree_shape.SetUnknownRank(shape->GetUnknownRank());
    return tree_shape;
}
} // namespace

// ---------------- NativeNodeDefImpl ----------------
bool NativeNodeDefImpl::ParseFromString(const std::string& str)
{
    (void)str;
    KERNEL_LOG_ERROR("Native backend does not support protobuf ParseFromString.");
    return false;
}

bool NativeNodeDefImpl::SerializeToString(std::string& str) const
{
    (void)str;
    KERNEL_LOG_ERROR("Native backend does not support protobuf SerializeToString.");
    return false;
}

void NativeNodeDefImpl::SetOpType(const std::string& op) { node_->SetOp(op); }

std::string NativeNodeDefImpl::GetOpType() const { return node_->GetOp(); }

std::shared_ptr<Tensor> NativeNodeDefImpl::AddInputs()
{
    KERNEL_LOG_ERROR("Native backend does not support programmatic AddInputs (use proto backend).");
    return std::shared_ptr<Tensor>(nullptr);
}

std::shared_ptr<Tensor> NativeNodeDefImpl::AddOutputs()
{
    KERNEL_LOG_ERROR("Native backend does not support programmatic AddOutputs (use proto backend).");
    return std::shared_ptr<Tensor>(nullptr);
}

bool NativeNodeDefImpl::AddAttrs(const std::string& name, const AttrValue* attr)
{
    (void)name;
    (void)attr;
    KERNEL_LOG_ERROR("Native backend does not support programmatic AddAttrs (use proto backend).");
    return false;
}

bool NativeNodeDefImpl::AddIntAttr(const std::string& name, int64_t value)
{
    const AicpuTransAttrValueInfo* existing = nullptr;
    if (node_->FindAttr(name, existing) == AicpuTransStatus::kOk || extra_attrs_.count(name) != 0U) {
        return false;
    }
    auto owner = std::make_shared<ge::aicpu_trans::AicpuNodeDefTransport>();
    auto& entry = owner->MutableNodeDef().AddAttr();
    entry.SetKey(name);
    AicpuTransAttrValueInfo wire_value;
    wire_value.SetI(value);
    entry.SetValue(wire_value);
    auto* impl = new (std::nothrow) NativeAttrValueImpl(owner, &entry.GetValue());
    if (impl == nullptr) {
        return false;
    }
    auto attr = CpuKernelUtils::CreateAttrValue(impl);
    if (attr == nullptr) {
        delete impl;
        return false;
    }
    return extra_attrs_.emplace(name, std::move(attr)).second;
}

bool NativeNodeDefImpl::HasAttr(const std::string& name) const
{
    const AicpuTransAttrValueInfo* existing = nullptr;
    return node_->FindAttr(name, existing) == AicpuTransStatus::kOk || extra_attrs_.count(name) != 0U;
}

int32_t NativeNodeDefImpl::InputsSize() const { return static_cast<int32_t>(node_->GetInputCount()); }

int32_t NativeNodeDefImpl::OutputsSize() const { return static_cast<int32_t>(node_->GetOutputCount()); }

std::shared_ptr<Tensor> NativeNodeDefImpl::MutableInputs(int32_t index) const
{
    if ((index < 0) || (static_cast<size_t>(index) >= node_->GetInputCount())) {
        KERNEL_LOG_ERROR("Index[%d] should be less than input tensors size[%zu] and not less than 0.", index,
                         node_->GetInputCount());
        return std::shared_ptr<Tensor>(nullptr);
    }
    const AicpuTransTensorInfo* tensor = nullptr;
    if (node_->GetInput(static_cast<size_t>(index), tensor) != AicpuTransStatus::kOk) {
        KERNEL_LOG_ERROR("Get input tensor[%d] from tree node def failed.", index);
        return std::shared_ptr<Tensor>(nullptr);
    }
    TensorImpl* impl = new (std::nothrow) NativeTensorImpl(owner_, MutableTensor(tensor));
    if (impl == nullptr) {
        KERNEL_LOG_ERROR("Create NativeTensorImpl for input tensor[%d] failed.", index);
        return std::shared_ptr<Tensor>(nullptr);
    }
    auto aicpu_tensor = CpuKernelUtils::CreateTensor(impl);
    if (aicpu_tensor == nullptr) {
        KERNEL_LOG_ERROR("Create input tensor[%d] wrapper failed.", index);
        delete impl;
    }
    return aicpu_tensor;
}

std::shared_ptr<Tensor> NativeNodeDefImpl::MutableOutputs(int32_t index) const
{
    if ((index < 0) || (static_cast<size_t>(index) >= node_->GetOutputCount())) {
        KERNEL_LOG_ERROR("Index[%d] should be less than output tensors size[%zu] and not less than 0.", index,
                         node_->GetOutputCount());
        return std::shared_ptr<Tensor>(nullptr);
    }
    const AicpuTransTensorInfo* tensor = nullptr;
    if (node_->GetOutput(static_cast<size_t>(index), tensor) != AicpuTransStatus::kOk) {
        KERNEL_LOG_ERROR("Get output tensor[%d] from tree node def failed.", index);
        return std::shared_ptr<Tensor>(nullptr);
    }
    TensorImpl* impl = new (std::nothrow) NativeTensorImpl(owner_, MutableTensor(tensor));
    if (impl == nullptr) {
        KERNEL_LOG_ERROR("Create NativeTensorImpl for output tensor[%d] failed.", index);
        return std::shared_ptr<Tensor>(nullptr);
    }
    auto aicpu_tensor = CpuKernelUtils::CreateTensor(impl);
    if (aicpu_tensor == nullptr) {
        KERNEL_LOG_ERROR("Create output tensor[%d] wrapper failed.", index);
        delete impl;
    }
    return aicpu_tensor;
}

std::unordered_map<std::string, std::shared_ptr<AttrValue>> NativeNodeDefImpl::Attrs() const
{
    std::unordered_map<std::string, std::shared_ptr<AttrValue>> ret;
    for (size_t i = 0; i < node_->GetAttrCount(); ++i) {
        const AicpuTransAttrEntryInfo* entry = nullptr;
        if (node_->GetAttr(i, entry) != AicpuTransStatus::kOk) {
            KERNEL_LOG_WARN("Get attr entry[%zu] from tree node def failed.", i);
            continue;
        }
        AttrValueImpl* impl = new (std::nothrow) NativeAttrValueImpl(owner_, &entry->GetValue());
        if (impl == nullptr) {
            KERNEL_LOG_WARN("Create NativeAttrValueImpl failed.");
            continue;
        }
        auto attr_value = CpuKernelUtils::CreateAttrValue(impl);
        if (attr_value == nullptr) {
            KERNEL_LOG_WARN("Create CreateAttrValue failed.");
            delete impl;
            continue;
        }
        // 与 PB map 一致，同名属性以后出现的条目为准。
        ret[entry->GetKey()] = std::move(attr_value);
    }
    ret.insert(extra_attrs_.begin(), extra_attrs_.end());
    return ret;
}

// ---------------- NativeTensorImpl ----------------
bool NativeTensorImpl::SetTensorShape(const TensorShape* shape)
{
    KERNEL_CHECK_NULLPTR(shape, false, "Tensor shape is null")
    node_->SetTensorShape(BuildShapeFromWrapper(shape));
    return true;
}

std::shared_ptr<TensorShape> NativeTensorImpl::GetTensorShape() const
{
    TensorShapeImpl* impl = new (std::nothrow) NativeTensorShapeImpl(owner_, &node_->GetTensorShape());
    if (impl == nullptr) {
        KERNEL_LOG_ERROR("Create NativeTensorShapeImpl failed.");
        return std::shared_ptr<TensorShape>(nullptr);
    }
    auto aicpu_shape = CpuKernelUtils::CreateTensorShape(impl);
    if (aicpu_shape == nullptr) {
        delete impl;
    }
    return aicpu_shape;
}

void NativeTensorImpl::SetDataType(DataType type) { node_->SetTensorType(static_cast<int32_t>(type)); }

DataType NativeTensorImpl::GetDataType() const { return static_cast<DataType>(node_->GetTensorType()); }

void NativeTensorImpl::SetData(void* addr)
{
    node_->SetDataPtr(static_cast<uint64_t>(reinterpret_cast<uintptr_t>(addr)));
}

void* NativeTensorImpl::GetData() const { return reinterpret_cast<void*>(static_cast<uintptr_t>(node_->GetDataPtr())); }

void NativeTensorImpl::SetDataSize(uint64_t size) { node_->SetDataSize(size); }

uint64_t NativeTensorImpl::GetDataSize() const { return node_->GetDataSize(); }

std::string NativeTensorImpl::GetName() const { return node_->GetName(); }

void NativeTensorImpl::SetName(const std::string& name) { node_->SetName(name); }

int64_t NativeTensorImpl::CalcDataSizeByShape() const
{
    int64_t data_size = NumElements();
    int64_t element_size = GetSizeByDataType(GetDataType());
    if ((data_size < 0) || (element_size < 0)) {
        KERNEL_LOG_WARN("Get tensor element number[%ld] or element type size[%ld] less than 0.", data_size,
                        element_size);
        return -1;
    }
    KERNEL_CHECK_ASSIGN_64S_MULTI(data_size, element_size, data_size, -1);
    return data_size;
}

int64_t NativeTensorImpl::NumElements() const { return DimsProduct(node_->GetTensorShape().GetDims()); }

// ---------------- NativeTensorShapeImpl ----------------
void NativeTensorShapeImpl::SetFormat(Format format)
{
    MutableShape(node_)->SetDataFormat(static_cast<int32_t>(format));
}

Format NativeTensorShapeImpl::GetFormat() const { return static_cast<Format>(node_->GetDataFormat()); }

bool NativeTensorShapeImpl::GetUnknownRank() const { return node_->GetUnknownRank(); }

void NativeTensorShapeImpl::SetUnknownRank(bool unknown_rank) { MutableShape(node_)->SetUnknownRank(unknown_rank); }

void NativeTensorShapeImpl::SetDimSizes(const std::vector<int64_t>& dims) { MutableShape(node_)->SetDims(dims); }

std::vector<int64_t> NativeTensorShapeImpl::GetDimSizes() const { return node_->GetDims(); }

int32_t NativeTensorShapeImpl::GetDims() const { return static_cast<int32_t>(node_->GetDims().size()); }

int64_t NativeTensorShapeImpl::GetDimSize(int32_t index) const
{
    const std::vector<int64_t>& dims = node_->GetDims();
    if ((index < 0) || (static_cast<size_t>(index) >= dims.size())) {
        KERNEL_LOG_ERROR("Dim index[%d] must be not less than 0 and not greater than dims size[%zu]", index,
                         dims.size());
        return 0;
    }
    return dims[static_cast<size_t>(index)];
}

int64_t NativeTensorShapeImpl::NumElements() const { return DimsProduct(node_->GetDims()); }

// ---------------- NativeAttrValueImpl ----------------
std::string NativeAttrValueImpl::GetString() const { return node_->GetString(); }

std::vector<std::string> NativeAttrValueImpl::GetListString() const { return node_->GetArray().GetSList(); }

void NativeAttrValueImpl::AddListString(const std::string& str) { SetListString({str}); }

int32_t NativeAttrValueImpl::ListStringSize() const
{
    return static_cast<int32_t>(node_->GetArray().GetSList().size());
}

void NativeAttrValueImpl::SetString(const std::string& byte) { MutableAttrValue(node_)->SetS(byte); }

void NativeAttrValueImpl::SetListString(const std::vector<std::string>& bytes)
{
    auto& array = MutableAttrValue(node_)->MutableArray();
    std::vector<std::string> s_list = array.GetSList();
    s_list.insert(s_list.end(), bytes.begin(), bytes.end());
    array.SetSList(s_list);
}

int64_t NativeAttrValueImpl::GetInt() const { return node_->GetI(); }

std::vector<int64_t> NativeAttrValueImpl::GetListInt() const { return node_->GetArray().GetIList(); }

std::vector<std::vector<int64_t>> NativeAttrValueImpl::GetListListInt() const
{
    std::vector<std::vector<int64_t>> ret;
    const AicpuTransListListIntInfo& list_list = node_->GetListListInt();
    for (size_t i = 0; i < list_list.GetListIntCount(); ++i) {
        const ge::aicpu_trans::AicpuTransListIntInfo* item = nullptr;
        if (list_list.GetListInt(i, item) != AicpuTransStatus::kOk) {
            KERNEL_LOG_ERROR("Get list int[%zu] from tree attr value failed.", i);
            return std::vector<std::vector<int64_t>>();
        }
        ret.emplace_back(item->GetListI());
    }
    return ret;
}

void NativeAttrValueImpl::AddListInt(int64_t i) { SetListInt({i}); }

int32_t NativeAttrValueImpl::ListIntSize() const { return static_cast<int32_t>(node_->GetArray().GetIList().size()); }

void NativeAttrValueImpl::SetInt(int64_t i) { MutableAttrValue(node_)->SetI(i); }

void NativeAttrValueImpl::SetListInt(const std::vector<int64_t>& list)
{
    auto& array = MutableAttrValue(node_)->MutableArray();
    std::vector<int64_t> i_list = array.GetIList();
    i_list.insert(i_list.end(), list.begin(), list.end());
    array.SetIList(i_list);
}

void NativeAttrValueImpl::SetListListInt(const std::vector<std::vector<int64_t>>& list)
{
    AicpuTransListListIntInfo list_list;
    for (const std::vector<int64_t>& item : list) {
        auto& list_int = list_list.AddListInt();
        list_int.SetListI(item);
    }
    MutableAttrValue(node_)->SetListListInt(list_list);
}

float NativeAttrValueImpl::GetFloat() const { return node_->GetF(); }

std::vector<float> NativeAttrValueImpl::GetListFloat() const { return node_->GetArray().GetFList(); }

void NativeAttrValueImpl::AddListFloat(float f) { SetListFloat({f}); }

int32_t NativeAttrValueImpl::ListFloatSize() const { return static_cast<int32_t>(node_->GetArray().GetFList().size()); }

void NativeAttrValueImpl::SetFloat(float f) { MutableAttrValue(node_)->SetF(f); }

void NativeAttrValueImpl::SetListFloat(const std::vector<float>& list)
{
    auto& array = MutableAttrValue(node_)->MutableArray();
    std::vector<float> f_list = array.GetFList();
    f_list.insert(f_list.end(), list.begin(), list.end());
    array.SetFList(f_list);
}

bool NativeAttrValueImpl::GetBool() const { return node_->GetB(); }

std::vector<bool> NativeAttrValueImpl::GetListBool() const { return node_->GetArray().GetBList(); }

void NativeAttrValueImpl::AddListBool(bool b) { SetListBool({b}); }

int32_t NativeAttrValueImpl::ListBoolSize() const { return static_cast<int32_t>(node_->GetArray().GetBList().size()); }

void NativeAttrValueImpl::SetBool(bool b) { MutableAttrValue(node_)->SetB(b); }

void NativeAttrValueImpl::SetListBool(const std::vector<bool>& list)
{
    auto& array = MutableAttrValue(node_)->MutableArray();
    std::vector<bool> b_list = array.GetBList();
    b_list.insert(b_list.end(), list.begin(), list.end());
    array.SetBList(b_list);
}

DataType NativeAttrValueImpl::GetDataType() const { return static_cast<DataType>(node_->GetType()); }

std::vector<DataType> NativeAttrValueImpl::GetListDataType() const
{
    std::vector<DataType> ret;
    const std::vector<int32_t>& type_list = node_->GetArray().GetTypeList();
    ret.reserve(type_list.size());
    for (const int32_t type : type_list) {
        ret.emplace_back(static_cast<DataType>(type));
    }
    return ret;
}

void NativeAttrValueImpl::AddListDataType(DataType type) { SetListDataType({type}); }

int32_t NativeAttrValueImpl::ListDataTypeSize() const
{
    return static_cast<int32_t>(node_->GetArray().GetTypeList().size());
}

void NativeAttrValueImpl::SetDataType(DataType type) { MutableAttrValue(node_)->SetType(static_cast<int32_t>(type)); }

void NativeAttrValueImpl::SetListDataType(const std::vector<DataType>& list)
{
    auto& array = MutableAttrValue(node_)->MutableArray();
    std::vector<int32_t> type_list = array.GetTypeList();
    for (const DataType type : list) {
        type_list.emplace_back(static_cast<int32_t>(type));
    }
    array.SetTypeList(type_list);
}

bool NativeAttrValueImpl::SetTensorShape(const TensorShape* shape)
{
    KERNEL_CHECK_NULLPTR(shape, false, "Shape is null")
    MutableAttrValue(node_)->SetShape(BuildShapeFromWrapper(shape));
    return true;
}

uint32_t NativeAttrValueImpl::SetListTensorShape(const std::vector<TensorShape*>& list)
{
    auto& array = MutableAttrValue(node_)->MutableArray();
    uint32_t copied = 0;
    for (size_t i = 0; i < list.size(); ++i) {
        auto& shape = array.AddShapeList();
        if (list[i] == nullptr || CpuKernelUtils::GetImpl(list[i]) == nullptr) {
            KERNEL_LOG_ERROR("Shape[%zu] is null.", i);
            continue;
        }
        shape = BuildShapeFromWrapper(list[i]);
        ++copied;
    }
    return copied;
}

std::shared_ptr<TensorShape> NativeAttrValueImpl::AddListTensorShape()
{
    auto& item = MutableAttrValue(node_)->MutableArray().AddShapeList();
    auto* impl = new (std::nothrow) NativeTensorShapeImpl(owner_, &item);
    if (impl == nullptr) {
        return nullptr;
    }
    auto result = CpuKernelUtils::CreateTensorShape(impl);
    if (result == nullptr) {
        delete impl;
    }
    return result;
}

std::shared_ptr<TensorShape> NativeAttrValueImpl::GetTensorShape() const
{
    TensorShapeImpl* impl = new (std::nothrow) NativeTensorShapeImpl(owner_, &MutableAttrValue(node_)->MutableShape());
    if (impl == nullptr) {
        KERNEL_LOG_ERROR("Create NativeTensorShapeImpl failed.");
        return std::shared_ptr<TensorShape>(nullptr);
    }
    auto tensorShape = CpuKernelUtils::CreateTensorShape(impl);
    if (tensorShape == nullptr) {
        delete impl;
    }
    return tensorShape;
}

std::vector<TensorShape> NativeAttrValueImpl::GetListTensorShape() const
{
    std::vector<TensorShape> ret;
    const auto& array = MutableAttrValue(node_)->MutableArray();
    for (size_t i = 0; i < array.GetShapeListCount(); ++i) {
        const AicpuTransTensorShapeInfo* shape = nullptr;
        if (array.GetShapeList(i, shape) != AicpuTransStatus::kOk) {
            KERNEL_LOG_ERROR("Get array shape[%zu] from tree attr value failed.", i);
            return std::vector<TensorShape>();
        }
        TensorShapeImpl* impl = new (std::nothrow) NativeTensorShapeImpl(owner_, shape);
        if (impl == nullptr) {
            KERNEL_LOG_ERROR("Create NativeTensorShapeImpl[%zu] failed.", i);
            return std::vector<TensorShape>();
        }
        auto tensorShape = CpuKernelUtils::CreateTensorShape(impl);
        if (tensorShape == nullptr) {
            delete impl;
            return std::vector<TensorShape>();
        }
        ret.emplace_back(*tensorShape);
    }
    return ret;
}

int32_t NativeAttrValueImpl::ListTensorShapeSize() const
{
    return static_cast<int32_t>(node_->GetArray().GetShapeListCount());
}

static bool CopyTensorToTree(const Tensor* tensor, AicpuTransTensorInfo& tree_tensor)
{
    KERNEL_CHECK_NULLPTR(tensor, false, "Tensor is null")
    auto shape = tensor->GetTensorShape();
    KERNEL_CHECK_NULLPTR(shape, false, "Get tensor shape is null")
    tree_tensor.SetTensorType(static_cast<int32_t>(tensor->GetDataType()));
    tree_tensor.SetTensorShape(BuildShapeFromWrapper(shape.get()));
    tree_tensor.SetName(CpuKernelUtils::GetTensorName(tensor));
    tree_tensor.SetDataPtr(static_cast<uint64_t>(reinterpret_cast<uintptr_t>(tensor->GetData())));
    tree_tensor.SetDataSize(tensor->GetDataSize());
    return true;
}

bool NativeAttrValueImpl::SetTensor(const Tensor* tensor)
{
    AicpuTransTensorInfo tree_tensor;
    if (!CopyTensorToTree(tensor, tree_tensor)) {
        return false;
    }
    MutableAttrValue(node_)->SetTensor(tree_tensor);
    return true;
}

uint32_t NativeAttrValueImpl::SetListTensor(const std::vector<Tensor*>& list)
{
    auto& array = MutableAttrValue(node_)->MutableArray();
    uint32_t ret = 0;
    for (const Tensor* tensor : list) {
        auto& slot = array.AddTensorList(); // PB reserves a slot even for a null input.
        if (CopyTensorToTree(tensor, slot)) {
            ++ret;
        }
    }
    return ret;
}

std::shared_ptr<Tensor> NativeAttrValueImpl::AddListTensor()
{
    auto& item = MutableAttrValue(node_)->MutableArray().AddTensorList();
    auto* impl = new (std::nothrow) NativeTensorImpl(owner_, &item);
    if (impl == nullptr) {
        return nullptr;
    }
    auto result = CpuKernelUtils::CreateTensor(impl);
    if (result == nullptr) {
        delete impl;
    }
    return result;
}

std::shared_ptr<Tensor> NativeAttrValueImpl::GetTensor() const
{
    TensorImpl* impl = new (std::nothrow) NativeTensorImpl(owner_, &MutableAttrValue(node_)->MutableTensor());
    if (impl == nullptr) {
        KERNEL_LOG_ERROR("Create NativeTensorImpl failed.");
        return std::shared_ptr<Tensor>(nullptr);
    }
    auto aicpuTensor = CpuKernelUtils::CreateTensor(impl);
    if (aicpuTensor == nullptr) {
        delete impl;
    }
    return aicpuTensor;
}

std::vector<Tensor> NativeAttrValueImpl::GetListTensor() const
{
    std::vector<Tensor> ret;
    const auto& array = MutableAttrValue(node_)->MutableArray();
    for (size_t i = 0; i < array.GetTensorListCount(); ++i) {
        const AicpuTransTensorInfo* tensor = nullptr;
        if (array.GetTensorList(i, tensor) != AicpuTransStatus::kOk) {
            KERNEL_LOG_ERROR("Get array tensor[%zu] from tree attr value failed.", i);
            return std::vector<Tensor>();
        }
        TensorImpl* impl = new (std::nothrow) NativeTensorImpl(owner_, MutableTensor(tensor));
        if (impl == nullptr) {
            KERNEL_LOG_ERROR("Create NativeTensorImpl[%zu] failed.", i);
            return std::vector<Tensor>();
        }
        auto aicpuTensor = CpuKernelUtils::CreateTensor(impl);
        if (aicpuTensor == nullptr) {
            delete impl;
            return std::vector<Tensor>();
        }
        ret.emplace_back(*aicpuTensor);
    }
    return ret;
}

int32_t NativeAttrValueImpl::ListTensorSize() const
{
    return static_cast<int32_t>(node_->GetArray().GetTensorListCount());
}

// ---------------- TLV NodeDef 工厂 ----------------
std::shared_ptr<NodeDef> CreateTlvNodeDef(const uint8_t* data, const size_t size)
{
    TransportOwner owner = std::make_shared<ge::aicpu_trans::AicpuNodeDefTransport>();
    if (owner->Deserialize(data, size) != AicpuTransStatus::kOk) {
        KERNEL_LOG_ERROR("Decode TLV node def payload failed, size[%zu].", size);
        return std::shared_ptr<NodeDef>(nullptr);
    }
    NativeNodeDefImpl* impl = new (std::nothrow) NativeNodeDefImpl(owner, &owner->MutableNodeDef());
    if (impl == nullptr) {
        KERNEL_LOG_ERROR("New NativeNodeDefImpl failed.");
        return std::shared_ptr<NodeDef>(nullptr);
    }
    return CpuKernelUtils::CreateNodeDef(impl);
}

} // namespace aicpu
