/**
 * Copyright (c) 2025 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */
#ifndef AICPU_CONTEXT_CPU_PROTO_TENSOR_IMPL_H
#define AICPU_CONTEXT_CPU_PROTO_TENSOR_IMPL_H
#include <functional>
#include <memory>

#include "cpu_tensor_shape.h"
#include "proto/cpu_tensor.pb.h"

namespace aicpu {
class ProtoTensorShapeImpl;

/*
 * TensorImpl：执行对象模型的张量后端抽象接口（后端选型见 tensor_shape_impl.h 注释）。
 */
class TensorImpl {
    friend class CpuKernelUtils;

public:
    TensorImpl() = default;
    virtual ~TensorImpl() = default;
    TensorImpl(const TensorImpl&) = delete;
    TensorImpl(TensorImpl&&) = delete;
    TensorImpl& operator=(const TensorImpl&) = delete;
    TensorImpl& operator=(TensorImpl&&) = delete;

    /*
     * set tensor shape value to tensor.
     * @param shape: tensor shape value need to set to tensor
     * @return bool: true->success, false->failed
     */
    virtual bool SetTensorShape(const TensorShape* shape) = 0;

    /*
     * get tensor shape value of tensor.
     * @return std::shared_ptr<TensorShape>: tensor shape value of tensor
     */
    virtual std::shared_ptr<TensorShape> GetTensorShape() const = 0;

    /*
     * set data type value to tensor.
     * @param type: data type value need to set to tensor
     */
    virtual void SetDataType(DataType type) = 0;

    /*
     * get data type value of tensor.
     * @return DataType: data type value of tensor
     */
    virtual DataType GetDataType() const = 0;

    /*
     * set data ptr to tensor.
     * @param addr: tensor data ptr
     */
    virtual void SetData(void* addr) = 0;

    /*
     * get data ptr of tensor.
     * @return void *: tensor data ptr
     */
    virtual void* GetData() const = 0;

    /*
     * set data size to tensor.
     * @param size: tensor data size
     */
    virtual void SetDataSize(uint64_t size) = 0;

    /*
     * get data size of tensor.
     * @return uint64_t: tensor data size
     */
    virtual uint64_t GetDataSize() const = 0;

    /*
     * get name of tensor.
     * @return std::string: tensor name
     */
    virtual std::string GetName() const = 0;

    /*
     * set name of tensor.
     * @param name: tensor name
     */
    virtual void SetName(const std::string& name) = 0;

    /*
     * calculate data size by tensor shape.
     * @return success->not less than 0, failed->less than 0
     */
    virtual int64_t CalcDataSizeByShape() const = 0;

    /*
     * get data elements number.
     * @return success->not less than 0, unknown->less than 0
     */
    virtual int64_t NumElements() const = 0;

    /*
     * proto 后端探测：proto 后端返回自身（用于跨包装对象写路径取 proto），其余后端返回 nullptr。
     */
    virtual class ProtoTensorImpl* AsProto();
};

/*
 * proto 后端：包装 aicpuops::Tensor（原 TensorImpl 实现平移，行为不变）。
 */
class ProtoTensorImpl : public TensorImpl {
public:
    ProtoTensorImpl(
        aicpuops::Tensor* tensor,
        std::function<void(aicpuops::Tensor*)> delFunc = [](const aicpuops::Tensor* p) { (void)p; })
        : tensor_(tensor, delFunc)
    {}

    ~ProtoTensorImpl() override = default;
    ProtoTensorImpl(const ProtoTensorImpl&) = delete;
    ProtoTensorImpl(ProtoTensorImpl&&) = delete;
    ProtoTensorImpl& operator=(const ProtoTensorImpl&) = delete;
    ProtoTensorImpl& operator=(ProtoTensorImpl&&) = delete;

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

    /*
     * get tensor proto.
     */
    aicpuops::Tensor* GetProto() const;

    class ProtoTensorImpl* AsProto() override { return this; }

private:
    std::shared_ptr<aicpuops::Tensor> tensor_{nullptr};
};
} // namespace aicpu
#endif // AICPU_CONTEXT_CPU_PROTO_TENSOR_IMPL_H
