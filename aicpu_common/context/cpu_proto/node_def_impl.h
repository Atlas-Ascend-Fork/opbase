/**
 * Copyright (c) 2025 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */
#ifndef AICPU_CONTEXT_CPU_PROTO_NODE_DEF_IMPL_H
#define AICPU_CONTEXT_CPU_PROTO_NODE_DEF_IMPL_H
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>

#include "cpu_attr_value.h"
#include "cpu_tensor.h"
#include "proto/cpu_node_def.pb.h"

namespace aicpu {
/*
 * NodeDefImpl：执行对象模型的节点后端抽象接口（后端选型见 tensor_shape_impl.h 注释）。
 * ParseFromString/SerializeToString 为 PB 线格式语义，仅 proto 后端支持；树后端为 TLV 解码直挂，
 * 编程式构造（NodeDefBuilder/Add*）过渡期走 proto 后端。
 */
class NodeDefImpl {
    friend class CpuKernelUtils;

public:
    NodeDefImpl() = default;
    virtual ~NodeDefImpl() = default;
    NodeDefImpl(const NodeDefImpl&) = delete;
    NodeDefImpl(NodeDefImpl&&) = delete;
    NodeDefImpl& operator=(const NodeDefImpl&) = delete;
    NodeDefImpl& operator=(NodeDefImpl&&) = delete;

    /*
     * parse parameter from string.
     * @return bool: true->success, false->failed
     */
    virtual bool ParseFromString(const std::string& str) = 0;

    /*
     * serialize string to node def.
     * @return bool: true->success, false->failed
     */
    virtual bool SerializeToString(std::string& str) const = 0;

    /*
     * set op type to node def.
     * @param op: op type
     */
    virtual void SetOpType(const std::string& op) = 0;

    /*
     * get op type of node def.
     * @return string: op type
     */
    virtual std::string GetOpType() const = 0;

    /*
     * add input tensor to node def.
     * @return shared_ptr<Tensor>: not null->success, null->failed
     */
    virtual std::shared_ptr<Tensor> AddInputs() = 0;

    /*
     * add output tensor to node def.
     * @return shared_ptr<Tensor>: not null->success, null->failed
     */
    virtual std::shared_ptr<Tensor> AddOutputs() = 0;

    /*
     * add attr to node def.
     * @param name: attr name
     * @param attr: attr need to add
     * @return bool: true->success, false->failed
     */
    virtual bool AddAttrs(const std::string& name, const AttrValue* attr) = 0;
    virtual bool AddIntAttr(const std::string& name, int64_t value);
    virtual bool HasAttr(const std::string& name) const = 0;

    /*
     * get input tensor size of node def.
     * @return int32_t: input tensor size of node def
     */
    virtual int32_t InputsSize() const = 0;

    /*
     * get output tensor size of node def.
     * @return int32_t: input tensor size of node def
     */
    virtual int32_t OutputsSize() const = 0;

    /*
     * get input tensor of node def.
     * @param index: index of input tensor
     * @return shared_ptr<Tensor>: input tensor ptr of node def
     */
    virtual std::shared_ptr<Tensor> MutableInputs(int32_t index) const = 0;

    /*
     * get output tensor of node def.
     * @param index: index of output tensor
     * @return shared_ptr<Tensor>: output tensor ptr of node def
     */
    virtual std::shared_ptr<Tensor> MutableOutputs(int32_t index) const = 0;

    /*
     * get attr of node def.
     * @return std::unordered_map<std::string, std::shared_ptr<AttrValue>>: attrs of node def
     */
    virtual std::unordered_map<std::string, std::shared_ptr<AttrValue> > Attrs() const = 0;
};

/*
 * proto 后端：包装 aicpuops::NodeDef（原 NodeDefImpl 实现平移，行为不变）。
 */
class ProtoNodeDefImpl : public NodeDefImpl {
public:
    ProtoNodeDefImpl(
        aicpuops::NodeDef* nodedef,
        std::function<void(aicpuops::NodeDef*)> del_func = [](const aicpuops::NodeDef* p) { (void)p; })
        : nodedef_(nodedef, del_func)
    {}

    ~ProtoNodeDefImpl() override = default;
    ProtoNodeDefImpl(const ProtoNodeDefImpl&) = delete;
    ProtoNodeDefImpl(ProtoNodeDefImpl&&) = delete;
    ProtoNodeDefImpl& operator=(const ProtoNodeDefImpl&) = delete;
    ProtoNodeDefImpl& operator=(ProtoNodeDefImpl&&) = delete;

    bool ParseFromString(const std::string& str) override;
    bool SerializeToString(std::string& str) const override;
    void SetOpType(const std::string& op) override;
    std::string GetOpType() const override;
    std::shared_ptr<Tensor> AddInputs() override;
    std::shared_ptr<Tensor> AddOutputs() override;
    bool AddAttrs(const std::string& name, const AttrValue* attr) override;
    bool HasAttr(const std::string& name) const override;
    int32_t InputsSize() const override;
    int32_t OutputsSize() const override;
    std::shared_ptr<Tensor> MutableInputs(int32_t index) const override;
    std::shared_ptr<Tensor> MutableOutputs(int32_t index) const override;
    std::unordered_map<std::string, std::shared_ptr<AttrValue> > Attrs() const override;

    /*
     * get node def proto.
     */
    aicpuops::NodeDef* GetProto() const;

private:
    std::shared_ptr<aicpuops::NodeDef> nodedef_{nullptr};
};
} // namespace aicpu
#endif // AICPU_CONTEXT_CPU_PROTO_NODE_DEF_IMPL_H
