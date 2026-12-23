/**
 * Copyright (c) 2025 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */
#ifndef AICPU_CONTEXT_CPU_PROTO_TENSOR_SHAPE_IMPL_H
#define AICPU_CONTEXT_CPU_PROTO_TENSOR_SHAPE_IMPL_H
#include <functional>
#include <memory>
#include <vector>

#include "cpu_types.h"
#include "proto/cpu_tensor_shape.pb.h"

namespace aicpu {
class ProtoTensorShapeImpl;

/*
 * TensorShapeImpl：执行对象模型的形状后端抽象接口。
 * 发布包装类（cpu_tensor_shape.h）仅持有 TensorShapeImpl 指针（opaque），具体内存表示由后端子类决定：
 *   - ProtoTensorShapeImpl：aicpuops::TensorShape proto 对象（原实现，语义不变）
 *   - TreeTensorShapeImpl（wire/tree_backend.h）：TLV 解码树 AicpuTransTensorShapeInfo 直挂
 * 内核二进制仅依赖包装类符号与布局，不感知后端差异。
 */
class TensorShapeImpl {
    friend class CpuKernelUtils;

public:
    TensorShapeImpl() = default;
    virtual ~TensorShapeImpl() = default;
    TensorShapeImpl(const TensorShapeImpl&) = delete;
    TensorShapeImpl(TensorShapeImpl&&) = delete;
    TensorShapeImpl& operator=(const TensorShapeImpl&) = delete;
    TensorShapeImpl& operator=(TensorShapeImpl&&) = delete;

    /*
     * set format value to tensor shape.
     * @param format: format value need to set to tensor shape
     */
    virtual void SetFormat(Format format) = 0;

    /*
     * get format value of tensor shape.
     * @return Format: format value of tensor shape
     */
    virtual Format GetFormat() const = 0;

    /*
     * get unknown rank value of tensor shape.
     * @return bool: unknown rank value of tensor shape
     */
    virtual bool GetUnknownRank() const = 0;

    /*
     * set unknown rank value to tensor shape.
     * @param unknown_rank: unknown rank value need to set to tensor shape
     */
    virtual void SetUnknownRank(bool unknown_rank) = 0;

    /*
     * set dims value to tensor shape.
     * @param dims: dims value need to set to tensor shape
     */
    virtual void SetDimSizes(const std::vector<int64_t>& dims) = 0;

    /*
     * get dims value of tensor shape.
     * @return std::vector<int64_t>: dims value of tensor shape
     */
    virtual std::vector<int64_t> GetDimSizes() const = 0;

    /*
     * get dim value of tensor shape index dim.
     * @param index: index dim of tensor shape
     * @return int64_t: dim value of tensor shape index dim
     */
    virtual int64_t GetDimSize(int32_t index) const = 0;

    /*
     * get dims size of tensor shape.
     * @return int32_t: dims size of tensor shape
     */
    virtual int32_t GetDims() const = 0;

    /*
     * get data elements number.
     * @return success->not less than 0, unknown->less than 0
     */
    virtual int64_t NumElements() const = 0;

    /*
     * proto 后端探测：proto 后端返回自身（用于跨包装对象写路径取 proto），其余后端返回 nullptr。
     */
    virtual class ProtoTensorShapeImpl* AsProto();
};

/*
 * proto 后端：包装 aicpuops::TensorShape（原 TensorShapeImpl 实现平移，行为不变）。
 */
class ProtoTensorShapeImpl : public TensorShapeImpl {
public:
    ProtoTensorShapeImpl(
        aicpuops::TensorShape* shape,
        std::function<void(aicpuops::TensorShape*)> del_func = [](const aicpuops::TensorShape* p) { (void)p; })
        : tensor_shape_(shape, del_func)
    {}

    ~ProtoTensorShapeImpl() override = default;
    ProtoTensorShapeImpl(const ProtoTensorShapeImpl&) = delete;
    ProtoTensorShapeImpl(ProtoTensorShapeImpl&&) = delete;
    ProtoTensorShapeImpl& operator=(const ProtoTensorShapeImpl&) = delete;
    ProtoTensorShapeImpl& operator=(ProtoTensorShapeImpl&&) = delete;

    void SetFormat(Format format) override;
    Format GetFormat() const override;
    bool GetUnknownRank() const override;
    void SetUnknownRank(bool unknown_rank) override;
    void SetDimSizes(const std::vector<int64_t>& dims) override;
    std::vector<int64_t> GetDimSizes() const override;
    int64_t GetDimSize(int32_t index) const override;
    int32_t GetDims() const override;
    int64_t NumElements() const override;

    /*
     * get tensor shape proto.
     */
    aicpuops::TensorShape* GetProto() const;

    class ProtoTensorShapeImpl* AsProto() override { return this; }

private:
    std::shared_ptr<aicpuops::TensorShape> tensor_shape_{nullptr};
};
} // namespace aicpu
#endif // AICPU_CONTEXT_CPU_PROTO_TENSOR_SHAPE_IMPL_H
