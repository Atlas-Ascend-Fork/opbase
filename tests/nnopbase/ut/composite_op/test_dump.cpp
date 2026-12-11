/**
 * Copyright (c) 2025 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */

#include "gtest/gtest.h"
#include <array>
#include <memory>

#include "acl/acl.h"
#include "opdev/make_op_executor.h"
#include "opdev/op_dfx.h"
#include "adump_pub.h"
#include "depends/dump/dump_stub.h"
#include "launch_arg_info.h"
#include "bridge_pool.h"
#include "op_dfx_internal.h"
#include "op_ctx_def.h"
#include "rts_arg.h"
#include "bridge_dfx.h"
#include "acl/acl_rt.h"
#include "test_comp_op_common.h"

using namespace op;
using namespace op::internal::test;

OP_TYPE_REGISTER(NonFiniteCheck);

namespace op {
namespace internal {
void OpCacheTid();
bool IsExceptionDumpEnable();
} // namespace internal
} // namespace op

char arr[100] = {0};
bool getSizeInfoAddr = false;
uint32_t spaceNum = 0;

class UtArgsExceptionDump : public Adx::DumpStub {
public:
    void* AdumpGetSizeInfoAddr(uint32_t space, uint32_t& atomicIndex)
    {
        spaceNum = space;
        atomicIndex = 1;
        getSizeInfoAddr = true;
        return (void*)arr;
    }
};

// 桩 aclrtGetThreadLastTaskIdAndStreamId 的固定输出约定（见 aclrt_stub.cpp）。
// 两值互异，用于识别两个出参顺序写反；旧接口桩不写出参（保持 0），借此区分任务标识取自哪个接口
constexpr uint32_t ACLRT_STUB_LAST_TASK_ID = 1024U;
constexpr uint32_t ACLRT_STUB_LAST_STREAM_ID = 7U;

// 记录登记到 adump 的异常算子信息，用于断言任务标识（taskId / streamId）的来源
class UtExceptionDumpRecorder : public Adx::DumpStub {
public:
    int32_t AdumpAddExceptionOperatorInfoV2(const Adx::OperatorInfoV2& opInfo) override
    {
        lastOpInfo = opInfo;
        recordCount++;
        return 0;
    }

    Adx::OperatorInfoV2 lastOpInfo{};
    uint32_t recordCount = 0;
};

class DumpUt : public testing::Test {
protected:
    static void SetUpTestCase() {}

    static void TearDownTestCase() {}
};

TEST_F(DumpUt, dump_l2)
{
    op::internal::GetLogApiInfo();
    op::internal::GenSummaryItemId("aaaaa", "bbbbb");
    op::GenOpTypeId("aaaaa");
    op::internal::GenKernelLauncherId("aaaaa");
    op::internal::OpGetTid();
    op::internal::OpCacheTid();
    op::internal::OpGetLogSequence();

    vector<int64_t> shapeA = {2, 1, 32, 16};
    aclDataType dtype1 = aclDataType::ACL_FLOAT16;
    auto storageShapeA = shapeA;
    void* deviceDataA = nullptr;
    vector<int64_t> stridesA = {2, 1, 32, 16};

    const aclTensor* tensor = aclCreateTensor(shapeA.data(), shapeA.size(), dtype1, stridesA.data(), 0,
                                              aclFormat::ACL_FORMAT_ND, storageShapeA.data(), storageShapeA.size(),
                                              deviceDataA);
    ;
    std::vector<const aclTensor*> in;
    op::internal::OpLogInfo info;
    in.push_back(tensor);
    const aclrtStream stream = 0;
    DumpL2(in, info, OpInputType, stream);
    aclDestroyTensor(tensor);
}

TEST_F(DumpUt, exception_dump) { op::internal::IsExceptionDumpEnable(); }

// L2 dump 的配套约定: 非连续/带偏移 tensor 的 storage shape 含 offset 前缀(storageSize = offset + viewSize),
// tensorAddr 必须是不带偏移的 storage 首地址, 若误用已含偏移的 GetData() 会与 storage shape 叠加导致越界读
TEST_F(DumpUt, prepare_l2_dump_tensor_uses_storage_addr_for_tensor_with_offset)
{
    vector<int64_t> viewDims = {3};
    vector<int64_t> strides = {1};
    vector<int64_t> storageDims = {83968};
    void* deviceData = nullptr;
    const aclTensor* tensor = aclCreateTensor(viewDims.data(), viewDims.size(), aclDataType::ACL_FLOAT, strides.data(),
                                              /*offset*/ 83965, aclFormat::ACL_FORMAT_ND, storageDims.data(),
                                              storageDims.size(), deviceData);
    ASSERT_NE(tensor, nullptr);

    std::vector<Adx::TensorInfoV2> dumpTensors;
    op::internal::PrepareL2DumpTensor(dumpTensors, {tensor}, OpInputType);
    ASSERT_EQ(dumpTensors.size(), 1UL);
    // 地址与 shape 配套: storage 首地址 + 完整 storage shape[83968]
    EXPECT_EQ(dumpTensors[0].tensorAddr, static_cast<int64_t*>(tensor->GetStorageAddr()));
    EXPECT_NE(dumpTensors[0].tensorAddr, static_cast<int64_t*>(tensor->GetData()));
    EXPECT_EQ(dumpTensors[0].shape, vector<int64_t>({83968}));
    EXPECT_EQ(dumpTensors[0].tensorSize, 83968UL * sizeof(float));

    aclDestroyTensor(tensor);
}

// L0 dump 的配套约定与 L2 相反: Contiguous 归一化后的 tensor(经 CreateView 构造, 与 ops-math
// l0op::Contiguous 同路径)地址为带偏移的下发地址, storage shape 已扣减 offset, 两者叠加恰好覆盖 view 数据;
// 若误改为 storage 首地址会读到偏移前的无关数据
TEST_F(DumpUt, prepare_dump_tensor_keeps_offset_addr_for_contiguous_view)
{
    vector<int64_t> viewDims = {3};
    vector<int64_t> strides = {1};
    vector<int64_t> storageDims = {83968};
    void* deviceData = nullptr;
    const aclTensor* tensor = aclCreateTensor(viewDims.data(), viewDims.size(), aclDataType::ACL_FLOAT, strides.data(),
                                              /*offset*/ 83965, aclFormat::ACL_FORMAT_ND, storageDims.data(),
                                              storageDims.size(), deviceData);
    ASSERT_NE(tensor, nullptr);
    aclOpExecutor executor;
    aclTensor* view = executor.CreateView(tensor, op::Shape({3}), /*offset*/ 83965);
    ASSERT_NE(view, nullptr);
    // 前置确认归一化形态: CreateView 后 storage shape 已扣减 offset, 与 Contiguous 输出一致
    ASSERT_EQ(view->GetStorageShape().GetShapeSize(), 3);

    std::vector<Adx::TensorInfoV2> dumpTensors;
    std::vector<op::internal::AddrRestorer> record;
    op::internal::PrepareDumpTensor(dumpTensors, {view}, OpInputType, record);
    ASSERT_EQ(dumpTensors.size(), 1UL);
    // 地址与 shape 配套: 带偏移的 GetData() + 扣减后 storage shape[3]
    EXPECT_EQ(dumpTensors[0].tensorAddr, static_cast<int64_t*>(view->GetData()));
    EXPECT_NE(dumpTensors[0].tensorAddr, static_cast<int64_t*>(view->GetStorageAddr()));
    EXPECT_EQ(dumpTensors[0].shape, vector<int64_t>({3}));
    EXPECT_EQ(dumpTensors[0].tensorSize, 3UL * sizeof(float));
    op::internal::RecoverAclTensorAddr(record);

    aclDestroyTensor(tensor);
}

TEST_F(DumpUt, exception_dump_assert)
{
    UtArgsExceptionDump dumpStub;
    Adx::DumpStub::GetInstance()->Install(&dumpStub);

    op::Shape outShape{100};
    int64_t inputData[8];
    aclIntArray self(inputData, 8);
    aclTensor out(outShape, op::DataType::DT_INT32, ge::FORMAT_ND, nullptr);
    aclTensor inputTensor(&self, op::DataType::DT_INT32);

    auto input_arg = OP_INPUT(&inputTensor);
    auto output_arg = OP_OUTPUT(&out);
    auto ctx = op::MakeOpArgContext(input_arg, output_arg);

    op::internal::ExpandableRtsArgBuffer buffer;
    buffer.Init(TEST_LAUNCH_ARG_INIT_CAP, TEST_TILING_HOST_DATA_INIT_CAP);
    op::internal::TilingData* tilingData = buffer.GetTilingDataPtr();
    tilingData->data_size_ = 60;

    op::internal::LaunchArgInfo argInfo(false, false, ctx);
    op::internal::RtsArg arg(true, argInfo, &buffer);
    arg.FillArgs(true);
    EXPECT_EQ(spaceNum, 4);
    EXPECT_EQ(getSizeInfoAddr, true);
    Adx::DumpStub::GetInstance()->UnInstall();
    op::DestroyOpArgContext(ctx);
}

// 异常 dump 登记的任务标识须成对取自 aclrtGetThreadLastTaskIdAndStreamId 的输出。
// 若退回“旧接口取 taskId + 入参流取 streamId”，两个值可能不属于同一任务（secondStream / 捕获态下配对错位）。
TEST_F(DumpUt, exception_dump_task_key_comes_from_last_task_api)
{
    UtExceptionDumpRecorder recorder;
    Adx::DumpStub::GetInstance()->Install(&recorder);

    const std::vector<Adx::TensorInfoV2> noTensor;
    op::internal::OpLogInfo opLogInfo;
    op::internal::AddExceptionDumpOperatorInfo(noTensor, noTensor, noTensor, opLogInfo, /*stream=*/nullptr);

    // 用 EXPECT 而非 ASSERT：断言失败也要走到下面的 UnInstall，否则线程局部的假实例指针会悬空
    EXPECT_EQ(recorder.recordCount, 1U);
    EXPECT_EQ(recorder.lastOpInfo.taskId, ACLRT_STUB_LAST_TASK_ID);
    EXPECT_EQ(recorder.lastOpInfo.streamId, ACLRT_STUB_LAST_STREAM_ID);

    Adx::DumpStub::GetInstance()->UnInstall();
}

// 5 参重载（算子缓存回放路径）是另一处独立调用封装函数的入口，同样须成对取自新接口
TEST_F(DumpUt, exception_dump_info_task_key_comes_from_last_task_api)
{
    UtExceptionDumpRecorder recorder;
    Adx::DumpStub::GetInstance()->Install(&recorder);

    const std::vector<op::Tensor*> noOpTensor;
    op::internal::OpLogInfo opLogInfo;
    op::internal::ExceptionDumpInfo exceptionDumpInfo;
    op::internal::PrepareExceptionDumpInfo(noOpTensor, noOpTensor, opLogInfo, exceptionDumpInfo, /*stream=*/nullptr);

    EXPECT_EQ(recorder.recordCount, 1U);
    EXPECT_EQ(recorder.lastOpInfo.taskId, ACLRT_STUB_LAST_TASK_ID);
    EXPECT_EQ(recorder.lastOpInfo.streamId, ACLRT_STUB_LAST_STREAM_ID);

    Adx::DumpStub::GetInstance()->UnInstall();
}

TEST_F(DumpUt, TraitsAclTensorAndIdxTest)
{
    op::Shape outShape{100};
    int64_t inputData[8];
    aclIntArray self(inputData, 8);
    static aclTensor out(outShape, op::DataType::DT_INT32, ge::FORMAT_ND, nullptr);
    static aclTensor inputTensor(&self, op::DataType::DT_INT32);

    aclTensor* inputTensorNull = nullptr;

    op::Shape selfShape{33, 15, 64};
    aclTensor input1(&self, op::DataType::DT_INT32);
    aclTensor input2(&self, op::DataType::DT_INT32);
    aclTensor* input3 = nullptr;
    aclTensor* input4 = nullptr;
    const aclTensor* inputTensorList[4] = {&input1, input3, &input2, input4};
    aclTensorList* inputList = aclCreateTensorList(inputTensorList, 4);
    aclTensorList* inputTensorListNull = nullptr;

    aclTensorList* workSapceList = aclCreateTensorList(inputTensorList, 4);

    auto input_arg = OP_INPUT(&inputTensor, inputTensorNull, inputList, inputTensorListNull);
    auto output_arg = OP_OUTPUT(&out);
    auto workspace_arg = OP_WORKSPACE(workSapceList);
    auto ctx = op::MakeOpArgContext(input_arg, output_arg, workspace_arg);

    std::vector<const aclTensor*> aclInTensors;
    std::vector<const aclTensor*> aclOutTensors;
    std::vector<const aclTensor*> aclWorkSpaceTensors;
    std::vector<uint32_t> inTensorsIdxList;
    std::vector<uint32_t> outTensorsIdxList;
    std::vector<uint32_t> workSpaceTensorsIdxList;

    int32_t currentIdx = -1;
    // not support for placeholders, not support core sync
    op::internal::TraitsAclTensorAndIdx(aclInTensors, inTensorsIdxList, *ctx->GetOpArg(op::OP_INPUT_ARG), false,
                                        currentIdx);
    EXPECT_EQ(inTensorsIdxList.size(), 3);
    EXPECT_EQ(inTensorsIdxList[0], 0);
    EXPECT_EQ(inTensorsIdxList[1], 1);
    EXPECT_EQ(inTensorsIdxList[2], 2);

    op::internal::TraitsAclTensorAndIdx(aclOutTensors, outTensorsIdxList, *ctx->GetOpArg(op::OP_OUTPUT_ARG), false,
                                        currentIdx);
    EXPECT_EQ(outTensorsIdxList.size(), 1);
    EXPECT_EQ(outTensorsIdxList[0], 3);

    op::internal::TraitsAclTensorAndIdx(aclWorkSpaceTensors, workSpaceTensorsIdxList,
                                        *ctx->GetOpArg(op::OP_WORKSPACE_ARG), false, currentIdx);
    EXPECT_EQ(workSpaceTensorsIdxList.size(), 2);
    EXPECT_EQ(workSpaceTensorsIdxList[0], 4);
    EXPECT_EQ(workSpaceTensorsIdxList[1], 5);

    // support for placeholders, not support core sync
    currentIdx = -1;
    inTensorsIdxList.clear();
    outTensorsIdxList.clear();
    workSpaceTensorsIdxList.clear();
    aclInTensors.clear();
    aclOutTensors.clear();
    aclWorkSpaceTensors.clear();
    op::internal::TraitsAclTensorAndIdx(aclInTensors, inTensorsIdxList, *ctx->GetOpArg(op::OP_INPUT_ARG), true,
                                        currentIdx);
    EXPECT_EQ(inTensorsIdxList.size(), 3);
    EXPECT_EQ(inTensorsIdxList[0], 0);
    EXPECT_EQ(inTensorsIdxList[1], 2);
    EXPECT_EQ(inTensorsIdxList[2], 4);

    op::internal::TraitsAclTensorAndIdx(aclOutTensors, outTensorsIdxList, *ctx->GetOpArg(op::OP_OUTPUT_ARG), true,
                                        currentIdx);
    EXPECT_EQ(outTensorsIdxList.size(), 1);
    EXPECT_EQ(outTensorsIdxList[0], 6);

    op::internal::TraitsAclTensorAndIdx(aclWorkSpaceTensors, workSpaceTensorsIdxList,
                                        *ctx->GetOpArg(op::OP_WORKSPACE_ARG), true, currentIdx);
    EXPECT_EQ(workSpaceTensorsIdxList.size(), 2);
    EXPECT_EQ(workSpaceTensorsIdxList[0], 7);
    EXPECT_EQ(workSpaceTensorsIdxList[1], 9);

    // support for placeholders, support core sync
    currentIdx = 0;
    inTensorsIdxList.clear();
    outTensorsIdxList.clear();
    workSpaceTensorsIdxList.clear();
    aclInTensors.clear();
    aclOutTensors.clear();
    aclWorkSpaceTensors.clear();
    op::internal::TraitsAclTensorAndIdx(aclInTensors, inTensorsIdxList, *ctx->GetOpArg(op::OP_INPUT_ARG), true,
                                        currentIdx);
    EXPECT_EQ(inTensorsIdxList.size(), 3);
    EXPECT_EQ(inTensorsIdxList[0], 1);
    EXPECT_EQ(inTensorsIdxList[1], 3);
    EXPECT_EQ(inTensorsIdxList[2], 5);

    op::internal::TraitsAclTensorAndIdx(aclOutTensors, outTensorsIdxList, *ctx->GetOpArg(op::OP_OUTPUT_ARG), true,
                                        currentIdx);
    EXPECT_EQ(outTensorsIdxList.size(), 1);
    EXPECT_EQ(outTensorsIdxList[0], 7);

    op::internal::TraitsAclTensorAndIdx(aclWorkSpaceTensors, workSpaceTensorsIdxList,
                                        *ctx->GetOpArg(op::OP_WORKSPACE_ARG), true, currentIdx);
    EXPECT_EQ(workSpaceTensorsIdxList.size(), 2);
    EXPECT_EQ(workSpaceTensorsIdxList[0], 8);
    EXPECT_EQ(workSpaceTensorsIdxList[1], 10);

    op::internal::DeAllocate(ctx);
    delete inputList;
    delete workSapceList;
    delete inputTensorListNull;
}

TEST_F(DumpUt, overflow_dump_check) { op::internal::IsOverflowDumpEnable(); }

TEST_F(DumpUt, overflow_dump_saturation)
{
    op::Shape selfShape{33, 15, 64};
    op::Shape outShape{33, 15, 64};
    op::Shape idxShape{33, 15, 64};
    op::Shape wsShape{32};

    int64_t dim = 0;
    bool descending = true;

    auto self = std::make_unique<aclTensor>(selfShape, op::DataType::DT_FLOAT16, op::Format::FORMAT_ND, nullptr);
    auto out = std::make_unique<aclTensor>(outShape, op::DataType::DT_FLOAT16, op::Format::FORMAT_ND, nullptr);
    auto idx = std::make_unique<aclTensor>(idxShape, op::DataType::DT_INT32, op::Format::FORMAT_ND, nullptr);

    uint32_t opType = op::OpTypeDict::ToOpType("Sort");
    auto input = OP_INPUT(self.get());
    auto output = OP_OUTPUT(out.get(), idx.get(), static_cast<aclTensor*>(nullptr),
                            static_cast<aclTensorList*>(nullptr));
    auto attr = OP_ATTR(dim, descending);

    auto ws1 = std::make_unique<aclTensor>(wsShape, op::DataType::DT_FLOAT16, op::Format::FORMAT_ND, nullptr);
    auto ws2 = std::make_unique<aclTensor>(wsShape, op::DataType::DT_FLOAT16, op::Format::FORMAT_ND, nullptr);
    auto ws3 = std::make_unique<aclTensor>(wsShape, op::DataType::DT_FLOAT16, op::Format::FORMAT_ND, nullptr);

    const aclTensor* wsArr[] = {ws1.get(), ws2.get(), ws3.get()};
    aclTensorList* wsList = aclCreateTensorList(wsArr, 3);

    auto wsArg = OP_WORKSPACE(wsList);
    auto ctx = op::MakeOpArgContext(input, output, attr, wsArg);
    aclOpExecutor executor;
    int dummyStream = 0;
    void* stream = &dummyStream;
    op::internal::OpLogInfo logInfo;
    aclnnStatus ret = OverflowDumpProcess(ctx, &executor, stream, logInfo);
    EXPECT_EQ(ret, ACLNN_SUCCESS);
    delete wsList;
    DestroyOpArgContext(ctx);
}

TEST_F(DumpUt, overflow_dump_infnan)
{
    aclrtFloatOverflowMode mode;
    aclrtGetDeviceSatMode(&mode);
    aclrtSetDeviceSatMode(ACL_RT_OVERFLOW_MODE_INFNAN);
    op::Shape selfShape{33, 15, 64};
    op::Shape outShape{33, 15, 64};
    op::Shape idxShape{33, 15, 64};
    op::Shape wsShape{32};

    int64_t dim = 0;
    bool descending = true;

    auto self = std::make_unique<aclTensor>(selfShape, op::DataType::DT_FLOAT16, op::Format::FORMAT_ND, nullptr);
    auto out = std::make_unique<aclTensor>(outShape, op::DataType::DT_FLOAT16, op::Format::FORMAT_ND, nullptr);
    auto idx = std::make_unique<aclTensor>(idxShape, op::DataType::DT_FLOAT16, op::Format::FORMAT_ND, nullptr);

    uint32_t opType = op::OpTypeDict::ToOpType("Sort");
    auto input = OP_INPUT(self.get());
    auto output = OP_OUTPUT(out.get(), idx.get());
    auto attr = OP_ATTR(dim, descending);

    auto ws1 = std::make_unique<aclTensor>(wsShape, op::DataType::DT_FLOAT16, op::Format::FORMAT_ND, nullptr);
    auto ws2 = std::make_unique<aclTensor>(wsShape, op::DataType::DT_FLOAT16, op::Format::FORMAT_ND, nullptr);
    auto ws3 = std::make_unique<aclTensor>(wsShape, op::DataType::DT_FLOAT16, op::Format::FORMAT_ND, nullptr);

    const aclTensor* wsArr[] = {ws1.get(), ws2.get(), ws3.get()};
    aclTensorList* wsList = aclCreateTensorList(wsArr, 3);

    auto wsArg = OP_WORKSPACE(wsList);
    auto ctx = op::MakeOpArgContext(input, output, attr, wsArg);
    aclOpExecutor executor;
    int dummyStream = 0;
    void* stream = &dummyStream;
    op::internal::OpLogInfo logInfo;
    aclnnStatus ret = OverflowDumpProcess(ctx, &executor, stream, logInfo);
    EXPECT_EQ(ret, ACLNN_SUCCESS);
    delete wsList;
    DestroyOpArgContext(ctx);
    aclrtSetDeviceSatMode(mode);
}