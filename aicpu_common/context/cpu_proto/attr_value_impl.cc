/**
 * Copyright (c) 2025 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */
#include "attr_value_impl.h"

#include "cpu_kernel_utils.h"
#include "log.h"
#include "tensor_impl.h"
#include "tensor_shape_impl.h"

namespace aicpu {
/*
 * get string value of attr.
 */
std::string ProtoAttrValueImpl::GetString() const { return attr_value_->s(); }

/*
 * get string list size of attr.
 */
int32_t ProtoAttrValueImpl::ListStringSize() const
{
    auto array = attr_value_->array();
    return array.s_size();
}

/*
 * get string list value of attr.
 */
std::vector<std::string> ProtoAttrValueImpl::GetListString() const
{
    std::vector<std::string> ret;
    auto array = attr_value_->array();
    for (int32_t i = 0; i < array.s_size(); i++) {
        ret.emplace_back(array.s(i));
    }
    return ret;
}

/*
 * set string list value to attr.
 */
void ProtoAttrValueImpl::SetListString(const std::vector<std::string>& bytes)
{
    auto array = attr_value_->mutable_array();
    KERNEL_CHECK_NULLPTR_VOID(array, "Protobuf mutable array is nullptr")
    for (const std::string& s : bytes) {
        array->add_s(s);
    }
}

/*
 * set string value to attr.
 */
void ProtoAttrValueImpl::SetString(const std::string& byte) { attr_value_->set_s(byte); }

/*
 * attr add string value to list.
 */
void ProtoAttrValueImpl::AddListString(const std::string& str)
{
    auto array = attr_value_->mutable_array();
    KERNEL_CHECK_NULLPTR_VOID(array, "Protobuf mutable array is nullptr")
    array->add_s(str);
}

/*
 * get int value of attr.
 */
int64_t ProtoAttrValueImpl::GetInt() const { return attr_value_->i(); }

/*
 * get int list value of attr.
 */
std::vector<int64_t> ProtoAttrValueImpl::GetListInt() const
{
    std::vector<int64_t> ret;
    auto array = attr_value_->array();
    for (int32_t i = 0; i < array.i_size(); i++) {
        ret.emplace_back(array.i(i));
    }
    return ret;
}

/*
 * attr add int value to list.
 */
void ProtoAttrValueImpl::AddListInt(int64_t i)
{
    auto array = attr_value_->mutable_array();
    KERNEL_CHECK_NULLPTR_VOID(array, "Protobuf mutable array is nullptr")
    array->add_i(i);
}

/*
 * get int list size of attr.
 */
int32_t ProtoAttrValueImpl::ListIntSize() const
{
    auto array = attr_value_->array();
    return array.i_size();
}

/*
 * set int value to attr.
 */
void ProtoAttrValueImpl::SetInt(int64_t i) { attr_value_->set_i(i); }

/*
 * set int list value to attr.
 */
void ProtoAttrValueImpl::SetListInt(const std::vector<int64_t>& list)
{
    auto array = attr_value_->mutable_array();
    KERNEL_CHECK_NULLPTR_VOID(array, "Protobuf mutable array is nullptr")
    for (const int64_t& i : list) {
        array->add_i(i);
    }
}

/*
 * get int list list value of attr.
 */
std::vector<std::vector<int64_t>> ProtoAttrValueImpl::GetListListInt() const
{
    auto array = attr_value_->list_list_int();
    std::vector<std::vector<int64_t>> ret;
    for (auto idx = 0; idx < array.list_list_i_size(); ++idx) {
        std::vector<int64_t> vec;
        for (auto i = 0; i < array.list_list_i(idx).list_i_size(); ++i) {
            vec.emplace_back(array.list_list_i(idx).list_i(i));
        }
        ret.emplace_back(vec);
    }
    return ret;
}

/*
 * set int list list value to attr.
 */
void ProtoAttrValueImpl::SetListListInt(const std::vector<std::vector<int64_t>>& list)
{
    auto array = attr_value_->mutable_list_list_int();
    array->clear_list_list_i();
    for (const std::vector<int64_t>& i : list) {
        const auto list_i = array->add_list_list_i();
        for (const int64_t val : i) {
            list_i->add_list_i(val);
        }
    }
}

/*
 * get float value of attr.
 */
float ProtoAttrValueImpl::GetFloat() const { return attr_value_->f(); }

/*
 * get float list value of attr.
 */
std::vector<float> ProtoAttrValueImpl::GetListFloat() const
{
    std::vector<float> ret;
    auto array = attr_value_->array();
    for (int32_t i = 0; i < array.f_size(); i++) {
        ret.emplace_back(array.f(i));
    }
    return ret;
}

/*
 * attr add float value to list.
 */
void ProtoAttrValueImpl::AddListFloat(float f)
{
    auto array = attr_value_->mutable_array();
    KERNEL_CHECK_NULLPTR_VOID(array, "Protobuf mutable array is nullptr")
    array->add_f(f);
}

/*
 * set float value to attr.
 */
void ProtoAttrValueImpl::SetFloat(float f) { attr_value_->set_f(f); }

/*
 * get float list size of attr.
 */
int32_t ProtoAttrValueImpl::ListFloatSize() const
{
    auto array = attr_value_->array();
    return array.f_size();
}

/*
 * set float list value to attr.
 */
void ProtoAttrValueImpl::SetListFloat(const std::vector<float>& list)
{
    auto array = attr_value_->mutable_array();
    KERNEL_CHECK_NULLPTR_VOID(array, "Protobuf mutable array is nullptr")
    for (const float& f : list) {
        array->add_f(f);
    }
}

/*
 * get bool value of attr.
 */
bool ProtoAttrValueImpl::GetBool() const { return attr_value_->b(); }

/*
 * get bool list value of attr.
 */
std::vector<bool> ProtoAttrValueImpl::GetListBool() const
{
    std::vector<bool> ret;
    auto array = attr_value_->array();
    for (int32_t i = 0; i < array.b_size(); i++) {
        ret.push_back(array.b(i));
    }
    return ret;
}

/*
 * attr add bool value to list.
 */
void ProtoAttrValueImpl::AddListBool(bool b)
{
    auto array = attr_value_->mutable_array();
    KERNEL_CHECK_NULLPTR_VOID(array, "Protobuf mutable array is nullptr")
    array->add_b(b);
}

/*
 * get bool list size of attr.
 */
int32_t ProtoAttrValueImpl::ListBoolSize() const
{
    auto array = attr_value_->array();
    return array.b_size();
}

/*
 * set bool value to attr.
 */
void ProtoAttrValueImpl::SetBool(bool b) { attr_value_->set_b(b); }

/*
 * set bool list value to attr.
 */
void ProtoAttrValueImpl::SetListBool(const std::vector<bool>& list)
{
    auto array = attr_value_->mutable_array();
    KERNEL_CHECK_NULLPTR_VOID(array, "Protobuf mutable array is nullptr")
    for (const bool& b : list) {
        array->add_b(b);
    }
}

/*
 * get data type value of attr.
 */
DataType ProtoAttrValueImpl::GetDataType() const { return static_cast<DataType>(attr_value_->type()); }

/*
 * get data type list value of attr.
 */
std::vector<DataType> ProtoAttrValueImpl::GetListDataType() const
{
    std::vector<DataType> ret;
    auto array = attr_value_->array();
    for (int32_t i = 0; i < array.type_size(); i++) {
        ret.emplace_back(static_cast<DataType>(array.type(i)));
    }
    return ret;
}

/*
 * attr add data type value to list.
 */
void ProtoAttrValueImpl::AddListDataType(DataType type)
{
    auto array = attr_value_->mutable_array();
    KERNEL_CHECK_NULLPTR_VOID(array, "Protobuf mutable array is nullptr")
    array->add_type(type);
}

/*
 * get data type list size of attr.
 */
int32_t ProtoAttrValueImpl::ListDataTypeSize() const
{
    auto array = attr_value_->array();
    return array.type_size();
}

/*
 * set data type value to attr.
 */
void ProtoAttrValueImpl::SetDataType(DataType type) { attr_value_->set_type(type); }

/*
 * set data type list value to attr.
 */
void ProtoAttrValueImpl::SetListDataType(const std::vector<DataType>& list)
{
    auto array = attr_value_->mutable_array();
    KERNEL_CHECK_NULLPTR_VOID(array, "Protobuf mutable array is nullptr")
    for (const DataType& type : list) {
        array->add_type(type);
    }
}

/*
 * set tensor shape value to attr.
 */
bool ProtoAttrValueImpl::SetTensorShape(const TensorShape* shape)
{
    KERNEL_CHECK_NULLPTR(shape, false, "Shape is null")

    auto tensorShape = attr_value_->mutable_shape();
    KERNEL_CHECK_NULLPTR(tensorShape, false, "Protobuf mutable tensor shape is null")
    auto impl = CpuKernelUtils::GetImpl(shape);
    KERNEL_CHECK_NULLPTR(impl, false, "Get impl is null")
    auto proto_impl = impl->AsProto();
    KERNEL_CHECK_NULLPTR(proto_impl, false, "Tensor shape backend is not protobuf")
    auto proto = proto_impl->GetProto();
    KERNEL_CHECK_NULLPTR(proto, false, "Get proto is null")
    *tensorShape = *(proto);
    return true;
}

/*
 * set tensor shape list value to attr.
 */
uint32_t ProtoAttrValueImpl::SetListTensorShape(const std::vector<TensorShape*>& list)
{
    uint32_t ret = 0;
    auto array = attr_value_->mutable_array();
    KERNEL_CHECK_NULLPTR(array, ret, "Protobuf mutable array is nullptr")

    for (size_t i = 0; i < list.size(); i++) {
        auto tmpShape = array->add_shape();
        if ((list[i] == nullptr) || (tmpShape == nullptr)) {
            KERNEL_LOG_ERROR("Shape[%zu] is null or protobuf add shape ret null.", i);
        } else {
            auto impl = CpuKernelUtils::GetImpl(list[i]);
            auto proto_impl = (impl == nullptr) ? nullptr : impl->AsProto();
            if ((proto_impl == nullptr) || (proto_impl->GetProto() == nullptr)) {
                KERNEL_LOG_ERROR("Get list[%zu] impl or proto is null.", i);
                continue;
            }
            *tmpShape = *(proto_impl->GetProto());
            ret++;
        }
    }

    return ret;
}

/*
 * attr add tensor shape value to list.
 */
std::shared_ptr<TensorShape> ProtoAttrValueImpl::AddListTensorShape()
{
    auto array = attr_value_->mutable_array();
    if (array == nullptr) {
        KERNEL_LOG_ERROR("Protobuf mutable array is nullptr.");
        return std::shared_ptr<TensorShape>(nullptr);
    }

    auto shape = array->add_shape();
    if (shape == nullptr) {
        KERNEL_LOG_ERROR("Protobuf mutable array add shape is nullptr.");
        return std::shared_ptr<TensorShape>(nullptr);
    }

    TensorShapeImpl* impl = new (std::nothrow) ProtoTensorShapeImpl(shape);
    if (impl == nullptr) {
        KERNEL_LOG_ERROR("Create TensorShapeImpl failed.");
        return std::shared_ptr<TensorShape>(nullptr);
    }

    auto tensorShape = CpuKernelUtils::CreateTensorShape(impl);
    if (tensorShape == nullptr) {
        delete impl;
    }
    return tensorShape;
}

/*
 * get tensor shape value of attr.
 */
std::shared_ptr<TensorShape> ProtoAttrValueImpl::GetTensorShape() const
{
    auto shape = attr_value_->mutable_shape();
    if (shape == nullptr) {
        KERNEL_LOG_ERROR("Protobuf mutable shape is nullptr.");
        return std::shared_ptr<TensorShape>(nullptr);
    }

    TensorShapeImpl* impl = new (std::nothrow) ProtoTensorShapeImpl(shape);
    if (impl == nullptr) {
        KERNEL_LOG_ERROR("Create TensorShapeImpl failed.");
        return std::shared_ptr<TensorShape>(nullptr);
    }

    auto tensorShape = CpuKernelUtils::CreateTensorShape(impl);
    if (tensorShape == nullptr) {
        delete impl;
    }
    return tensorShape;
}

/*
 * get tensor shape list value of attr.
 */
std::vector<TensorShape> ProtoAttrValueImpl::GetListTensorShape() const
{
    std::vector<TensorShape> ret;
    auto array = attr_value_->mutable_array();
    KERNEL_CHECK_NULLPTR(array, ret, "Protobuf mutable array is nullptr")
    for (int32_t i = 0; i < array->shape_size(); i++) {
        auto shape = array->mutable_shape(i);
        if (shape == nullptr) {
            KERNEL_LOG_ERROR("Protobuf mutable shape[%d] is nullptr.", i);
            return std::vector<TensorShape>();
        }

        TensorShapeImpl* impl = new (std::nothrow) ProtoTensorShapeImpl(shape);
        if (impl == nullptr) {
            KERNEL_LOG_ERROR("Create TensorShapeImpl[%d] failed.", i);
            return std::vector<TensorShape>();
        } else {
            auto tensorShape = CpuKernelUtils::CreateTensorShape(impl);
            if (tensorShape == nullptr) {
                delete impl;
                return std::vector<TensorShape>();
            }
            ret.emplace_back(*tensorShape);
        }
    }
    return ret;
}

/*
 * get tensor shape list size of attr.
 */
int32_t ProtoAttrValueImpl::ListTensorShapeSize() const
{
    auto array = attr_value_->array();
    return array.shape_size();
}

/*
 * set tensor value to attr.
 */
bool ProtoAttrValueImpl::SetTensor(const Tensor* tensor)
{
    KERNEL_CHECK_NULLPTR(tensor, false, "Tensor is null")
    auto tensorPtr = attr_value_->mutable_tensor();
    KERNEL_CHECK_NULLPTR(tensorPtr, false, "Protobuf mutable tensor is nullptr")
    auto impl = CpuKernelUtils::GetImpl(tensor);
    KERNEL_CHECK_NULLPTR(impl, false, "Get impl is nullptr")
    auto proto_impl = impl->AsProto();
    KERNEL_CHECK_NULLPTR(proto_impl, false, "Tensor backend is not protobuf")
    auto proto = proto_impl->GetProto();
    KERNEL_CHECK_NULLPTR(proto, false, "Get proto is nullptr")
    *tensorPtr = *(proto);
    return true;
}

/*
 * set tensor list value to attr.
 */
uint32_t ProtoAttrValueImpl::SetListTensor(const std::vector<Tensor*>& list)
{
    uint32_t ret = 0;
    auto array = attr_value_->mutable_array();
    KERNEL_CHECK_NULLPTR(array, ret, "Protobuf mutable array is nullptr")
    for (size_t i = 0; i < list.size(); i++) {
        auto tensorPtr = array->add_tensor();
        if ((list[i] == nullptr) || (tensorPtr == nullptr)) {
            KERNEL_LOG_WARN("Tensor[%zu] is null or protobuf add tensor ret null.", i);
        } else {
            auto impl = CpuKernelUtils::GetImpl(list[i]);
            auto proto_impl = (impl == nullptr) ? nullptr : impl->AsProto();
            if ((proto_impl == nullptr) || (proto_impl->GetProto() == nullptr)) {
                KERNEL_LOG_WARN("Get list[%zu] impl or proto is null.", i);
                continue;
            }
            *tensorPtr = *(proto_impl->GetProto());
            ret++;
        }
    }
    return ret;
}

/*
 * attr add tensor value to list.
 */
std::shared_ptr<Tensor> ProtoAttrValueImpl::AddListTensor()
{
    auto array = attr_value_->mutable_array();
    if (array == nullptr) {
        KERNEL_LOG_ERROR("Protobuf mutable array is nullptr.");
        return std::shared_ptr<Tensor>(nullptr);
    }

    auto tensor = array->add_tensor();
    if (tensor == nullptr) {
        KERNEL_LOG_ERROR("Protobuf mutable array add tensor is nullptr.");
        return std::shared_ptr<Tensor>(nullptr);
    }

    TensorImpl* impl = new (std::nothrow) ProtoTensorImpl(tensor);
    if (impl == nullptr) {
        KERNEL_LOG_ERROR("Create TensorImpl failed.");
        return std::shared_ptr<Tensor>(nullptr);
    }

    auto aicpuTensor = CpuKernelUtils::CreateTensor(impl);
    if (aicpuTensor == nullptr) {
        delete impl;
    }
    return aicpuTensor;
}

/*
 * get tensor value of attr.
 */
std::shared_ptr<Tensor> ProtoAttrValueImpl::GetTensor() const
{
    auto tensor = attr_value_->mutable_tensor();
    if (tensor == nullptr) {
        KERNEL_LOG_ERROR("Protobuf mutable tensor is nullptr.");
        return std::shared_ptr<Tensor>(nullptr);
    }

    TensorImpl* impl = new (std::nothrow) ProtoTensorImpl(tensor);
    if (impl == nullptr) {
        KERNEL_LOG_ERROR("Create TensorImpl failed.");
        return std::shared_ptr<Tensor>(nullptr);
    }

    auto aicpuTensor = CpuKernelUtils::CreateTensor(impl);
    if (aicpuTensor == nullptr) {
        delete impl;
    }
    return aicpuTensor;
}

/*
 * get tensor list value of attr.
 */
std::vector<Tensor> ProtoAttrValueImpl::GetListTensor() const
{
    std::vector<Tensor> ret;
    auto array = attr_value_->mutable_array();
    KERNEL_CHECK_NULLPTR(array, ret, "Protobuf mutable array is nullptr")
    for (int32_t i = 0; i < array->tensor_size(); i++) {
        auto tensor = array->mutable_tensor(i);
        if (tensor == nullptr) {
            KERNEL_LOG_ERROR("Protobuf mutable tensor is nullptr.");
            return std::vector<Tensor>();
        }

        TensorImpl* impl = new (std::nothrow) ProtoTensorImpl(tensor);
        if (impl == nullptr) {
            KERNEL_LOG_ERROR("Create TensorImpl[%d] failed.", i);
            return std::vector<Tensor>();
        } else {
            auto aicpuTensor = CpuKernelUtils::CreateTensor(impl);
            if (aicpuTensor == nullptr) {
                delete impl;
                return std::vector<Tensor>();
            }
            ret.emplace_back(*aicpuTensor);
        }
    }
    return ret;
}

/*
 * get tensor list size of attr.
 */
int32_t ProtoAttrValueImpl::ListTensorSize() const
{
    auto array = attr_value_->array();
    return array.tensor_size();
}

/*
 * get attr proto.
 */
aicpuops::AttrValue* ProtoAttrValueImpl::GetProto() const { return attr_value_.get(); }

ProtoAttrValueImpl* AttrValueImpl::AsProto() { return nullptr; }
} // namespace aicpu
