/**
 * Copyright (c) 2025 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */
#ifndef AICPU_CONTEXT_CPU_PROTO_ATTR_VALUE_IMPL_H
#define AICPU_CONTEXT_CPU_PROTO_ATTR_VALUE_IMPL_H
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "cpu_tensor.h"
#include "cpu_tensor_shape.h"
#include "proto/cpu_attr.pb.h"

namespace aicpu {
class ProtoAttrValueImpl;

/*
 * AttrValueImpl：执行对象模型的属性值后端抽象接口（后端选型见 tensor_shape_impl.h 注释）。
 * 读路径为全集；写路径中 Add* 系列（逐项追加构造）仅 proto 后端支持（NodeDefBuilder 编程式构造走 proto 后端），
 * 树后端服务于"解码即执行"路径（读 + io 回填 + 整值 Set）。
 */
class AttrValueImpl {
    friend class CpuKernelUtils;

public:
    AttrValueImpl() = default;
    virtual ~AttrValueImpl() = default;
    AttrValueImpl(const AttrValueImpl&) = delete;
    AttrValueImpl(AttrValueImpl&&) = delete;
    AttrValueImpl& operator=(const AttrValueImpl&) = delete;
    AttrValueImpl& operator=(AttrValueImpl&&) = delete;

    /*
     * get string value of attr.
     * @return string: string value of attr
     */
    virtual std::string GetString() const = 0;

    /*
     * get string list value of attr.
     * @return vector<std::string>: string list value of attr
     */
    virtual std::vector<std::string> GetListString() const = 0;

    /*
     * attr add string value to list.
     * @param string: string value need to add to list
     */
    virtual void AddListString(const std::string& str) = 0;

    /*
     * get string list size of attr.
     * @return int32_t: string list size of attr
     */
    virtual int32_t ListStringSize() const = 0;

    /*
     * set string value to attr.
     * @param string: string value need to set to attr
     */
    virtual void SetString(const std::string& byte) = 0;

    /*
     * set string list value to attr.
     * @param vector<std::string>: string list value need to set to attr
     */
    virtual void SetListString(const std::vector<std::string>& bytes) = 0;

    /*
     * get int value of attr.
     * @return int64_t: int value of attr
     */
    virtual int64_t GetInt() const = 0;

    /*
     * get int list value of attr.
     * @return vector<int64_t>: int list value of attr
     */
    virtual std::vector<int64_t> GetListInt() const = 0;

    /*
     * get int list list value of attr.
     * @return vector<vector<int64_t>>: int list list value of attr
     */
    virtual std::vector<std::vector<int64_t>> GetListListInt() const = 0;

    /*
     * attr add int value to list.
     * @param i: int value need to add to list
     */
    virtual void AddListInt(int64_t i) = 0;

    /*
     * get int list size of attr.
     * @return int32_t: int list size of attr
     */
    virtual int32_t ListIntSize() const = 0;

    /*
     * set int value to attr.
     * @param i: int value need to set to attr
     */
    virtual void SetInt(int64_t i) = 0;

    /*
     * set int list value to attr.
     * @param vector<int64_t>: int list value need to set to attr
     */
    virtual void SetListInt(const std::vector<int64_t>& list) = 0;

    /*
     * set int list list value to attr.
     * @param vector<vector<int64_t>>: int list list value need to set to attr
     */
    virtual void SetListListInt(const std::vector<std::vector<int64_t>>& list) = 0;

    /*
     * get float value of attr.
     * @return float: float value of attr
     */
    virtual float GetFloat() const = 0;

    /*
     * get float list value of attr.
     * @return vector<float>: float list value of attr
     */
    virtual std::vector<float> GetListFloat() const = 0;

    /*
     * attr add float value to list.
     * @param f: float value need to add to list
     */
    virtual void AddListFloat(float f) = 0;

    /*
     * get float list size of attr.
     * @return int32_t: float list size of attr
     */
    virtual int32_t ListFloatSize() const = 0;

    /*
     * set float value to attr.
     * @param f: float value need to set to attr
     */
    virtual void SetFloat(float f) = 0;

    /*
     * set float list value to attr.
     * @param vector<float>: float list value need to set to attr
     */
    virtual void SetListFloat(const std::vector<float>& list) = 0;

    /*
     * get bool value of attr.
     * @return bool: bool value of attr
     */
    virtual bool GetBool() const = 0;

    /*
     * get bool list value of attr.
     * @return vector<bool>: bool list value of attr
     */
    virtual std::vector<bool> GetListBool() const = 0;

    /*
     * attr add bool value to list.
     * @param b: bool value need to add to list
     */
    virtual void AddListBool(bool b) = 0;

    /*
     * get bool list size of attr.
     * @return int32_t: bool list size of attr
     */
    virtual int32_t ListBoolSize() const = 0;

    /*
     * set bool value to attr.
     * @param b: bool value need to set to attr
     */
    virtual void SetBool(bool b) = 0;

    /*
     * set bool list value to attr.
     * @param vector<bool>: bool list value need to set to attr
     */
    virtual void SetListBool(const std::vector<bool>& list) = 0;

    /*
     * get data type value of attr.
     * @return DataType: data type value of attr
     */
    virtual DataType GetDataType() const = 0;

    /*
     * get data type list value of attr.
     * @return vector<DataType>: data type list value of attr
     */
    virtual std::vector<DataType> GetListDataType() const = 0;

    /*
     * attr add data type value to list.
     * @param type: data type value need to add to list
     */
    virtual void AddListDataType(DataType type) = 0;

    /*
     * get data type list size of attr.
     * @return int32_t: data type list size of attr
     */
    virtual int32_t ListDataTypeSize() const = 0;

    /*
     * set data type value to attr.
     * @param type: data type value need to set to attr
     */
    virtual void SetDataType(DataType type) = 0;

    /*
     * set data type list value to attr.
     * @param vector<DataType>: data type list value need to set to attr
     */
    virtual void SetListDataType(const std::vector<DataType>& list) = 0;

    /*
     * set tensor shape value to attr.
     * @param shape: tensor shape value need to set to attr
     * @return bool: true->success false->failed
     */
    virtual bool SetTensorShape(const TensorShape* shape) = 0;

    /*
     * set tensor shape list value to attr.
     * @param vector<TensorShape>: tensor shape list value need to set to attr
     * @return uint32_t: success number
     */
    virtual uint32_t SetListTensorShape(const std::vector<TensorShape*>& list) = 0;

    /*
     * attr add tensor shape value to list.
     * @return shared_ptr<TensorShape>: tensor shape value ptr added to list
     */
    virtual std::shared_ptr<TensorShape> AddListTensorShape() = 0;

    /*
     * get tensor shape value of attr.
     * @return TensorShape: tensor shape value of attr
     */
    virtual std::shared_ptr<TensorShape> GetTensorShape() const = 0;

    /*
     * get tensor shape list value of attr.
     * @return vector<TensorShape>: tensor shape list value of attr
     */
    virtual std::vector<TensorShape> GetListTensorShape() const = 0;

    /*
     * get tensor shape list size of attr.
     * @return int32_t: tensor shape list size of attr
     */
    virtual int32_t ListTensorShapeSize() const = 0;

    /*
     * set tensor value to attr.
     * @param tensor: tensor value need to set to attr
     * @return bool: true->success false->failed
     */
    virtual bool SetTensor(const Tensor* tensor) = 0;

    /*
     * set tensor list value to attr.
     * @param vector<Tensor>: tensor list value need to set to attr
     * @return uint32_t: success number
     */
    virtual uint32_t SetListTensor(const std::vector<Tensor*>& list) = 0;

    /*
     * attr add tensor value to list.
     * @return shared_ptr<Tensor>: tensor value ptr added to list
     */
    virtual std::shared_ptr<Tensor> AddListTensor() = 0;

    /*
     * get tensor value of attr.
     * @return Tensor: tensor value of attr
     */
    virtual std::shared_ptr<Tensor> GetTensor() const = 0;

    /*
     * get tensor list value of attr.
     * @return vector<Tensor>: tensor list value of attr
     */
    virtual std::vector<Tensor> GetListTensor() const = 0;

    /*
     * get tensor list size of attr.
     * @return int32_t: tensor list size of attr
     */
    virtual int32_t ListTensorSize() const = 0;

    /*
     * proto 后端探测：proto 后端返回自身（用于跨包装对象写路径取 proto），其余后端返回 nullptr。
     */
    virtual class ProtoAttrValueImpl* AsProto();
};

/*
 * proto 后端：包装 aicpuops::AttrValue（原 AttrValueImpl 实现平移，行为不变）。
 */
class ProtoAttrValueImpl : public AttrValueImpl {
public:
    ProtoAttrValueImpl(
        aicpuops::AttrValue* attr,
        std::function<void(aicpuops::AttrValue*)> del_func = [](const aicpuops::AttrValue* p) { (void)p; })
        : attr_value_(attr, del_func)
    {}

    ~ProtoAttrValueImpl() override = default;
    ProtoAttrValueImpl(const ProtoAttrValueImpl&) = delete;
    ProtoAttrValueImpl(ProtoAttrValueImpl&&) = delete;
    ProtoAttrValueImpl& operator=(const ProtoAttrValueImpl&) = delete;
    ProtoAttrValueImpl& operator=(ProtoAttrValueImpl&&) = delete;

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

    /*
     * get attr proto.
     */
    aicpuops::AttrValue* GetProto() const;

    class ProtoAttrValueImpl* AsProto() override { return this; }

private:
    std::shared_ptr<aicpuops::AttrValue> attr_value_{nullptr};
};
} // namespace aicpu
#endif // AICPU_CONTEXT_CPU_PROTO_ATTR_VALUE_IMPL_H
