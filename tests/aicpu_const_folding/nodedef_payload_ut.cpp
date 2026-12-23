/**
 * Copyright (c) 2026 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */

#include <gtest/gtest.h>

#include "cpu_context.h"
#include "cpu_kernel_utils.h"
#include "status.h"
#include "wire/aicpu_transport_info.h"

namespace {
using aicpu::CpuKernelUtils;
using ge::aicpu_trans::AicpuNodeDefTransport;
using ge::aicpu_trans::AicpuTransAttrValueInfo;
using ge::aicpu_trans::AicpuTransStatus;
using ge::aicpu_trans::AicpuTransTensorShapeInfo;

TEST(NodeDefPayloadTest, MagicSelectsDecoderAndRejectsTruncatedTlv)
{
    const char pb[] = {0x12, 0x01, 'A'};
    auto pb_node = CpuKernelUtils::CreateNodeDefFromPayload(pb, sizeof(pb));
    ASSERT_NE(pb_node, nullptr);
    EXPECT_EQ(pb_node->GetOpType(), "A");

    AicpuNodeDefTransport transport;
    transport.MutableNodeDef().SetOp("A");
    transport.MutableNodeDef().AddOutput().SetTensorShape(AicpuTransTensorShapeInfo{});
    std::vector<uint8_t> bytes;
    ASSERT_EQ(transport.Serialize(bytes), AicpuTransStatus::kOk);
    ASSERT_GE(bytes.size(), 4U);
    EXPECT_EQ(std::vector<uint8_t>(bytes.begin(), bytes.begin() + 4), (std::vector<uint8_t>{1, 0x56, 0x44, 0x4e}));
    const auto* payload = reinterpret_cast<const char*>(bytes.data());
    EXPECT_EQ(CpuKernelUtils::CreateNodeDefFromPayload(payload, 4), nullptr);
    auto tlv_node = CpuKernelUtils::CreateNodeDefFromPayload(payload, bytes.size());
    ASSERT_NE(tlv_node, nullptr);
    EXPECT_EQ(tlv_node->GetOpType(), pb_node->GetOpType());
    aicpu::CpuKernelContext ctx(aicpu::HOST);
    ASSERT_EQ(ctx.Init(tlv_node.get()), aicpu::KERNEL_STATUS_OK);
    bytes.clear();
    tlv_node.reset();
    auto* output = ctx.Output(0);
    ASSERT_NE(output, nullptr);
    auto shape = output->GetTensorShape();
    ASSERT_NE(shape, nullptr);
    shape->SetDimSizes({2, 3});
    EXPECT_EQ(output->GetTensorShape()->GetDimSizes(), (std::vector<int64_t>{2, 3}));
}

TEST(NodeDefPayloadTest, EmptyKeyRoundTripsAndListAccessMatchesPb)
{
    auto pb_source = CpuKernelUtils::CreateNodeDef();
    ASSERT_NE(pb_source, nullptr);
    auto pb_value = CpuKernelUtils::CreateAttrValue();
    ASSERT_NE(pb_value, nullptr);
    pb_value->SetInt(7);
    ASSERT_TRUE(pb_source->AddAttrs("", pb_value.get()));
    std::string pb;
    ASSERT_TRUE(pb_source->SerializeToString(pb));
    auto pb_node = CpuKernelUtils::CreateNodeDefFromPayload(pb.data(), pb.size());
    ASSERT_NE(pb_node, nullptr);

    AicpuNodeDefTransport tlv;
    auto& attr = tlv.MutableNodeDef().AddAttr();
    attr.SetKey("");
    AicpuTransAttrValueInfo value;
    value.SetI(7);
    attr.SetValue(value);
    auto& dynamic = tlv.MutableNodeDef().AddDymInput();
    dynamic.SetKey("");
    dynamic.SetNum(1);
    std::vector<uint8_t> bytes;
    ASSERT_EQ(tlv.Serialize(bytes), AicpuTransStatus::kOk);
    auto tlv_node = CpuKernelUtils::CreateNodeDefFromPayload(reinterpret_cast<const char*>(bytes.data()), bytes.size());
    ASSERT_NE(tlv_node, nullptr);
    const auto pb_attrs = pb_node->Attrs();
    const auto tlv_attrs = tlv_node->Attrs();
    ASSERT_EQ(pb_attrs.count(""), 1U);
    ASSERT_EQ(tlv_attrs.count(""), 1U);
    for (const auto& wrapped : {pb_attrs.at(""), tlv_attrs.at("")}) {
        EXPECT_EQ(wrapped->GetInt(), 7);
        EXPECT_TRUE(wrapped->GetListTensor().empty());
        EXPECT_EQ(wrapped->GetInt(), 0);
        wrapped->SetInt(9);
        EXPECT_TRUE(wrapped->GetListTensorShape().empty());
        EXPECT_EQ(wrapped->GetInt(), 0);
    }
}

TEST(NodeDefPayloadTest, RejectsInconsistentTlvHeaderAndPreservesDecodedNode)
{
    AicpuNodeDefTransport source;
    source.MutableNodeDef().SetOp("Add");
    std::vector<uint8_t> bytes;
    ASSERT_EQ(source.Serialize(bytes), AicpuTransStatus::kOk);

    AicpuNodeDefTransport decoded;
    ASSERT_EQ(decoded.Deserialize(bytes.data(), bytes.size()), AicpuTransStatus::kOk);
    for (const size_t offset : {ge::wire::kVersionOffset, ge::wire::kHeaderSizeOffset, ge::wire::kTotalSizeOffset,
                                ge::wire::kRecordCountOffset}) {
        SCOPED_TRACE(offset);
        auto inconsistent = bytes;
        inconsistent[offset] ^= 1U;
        EXPECT_NE(decoded.Deserialize(inconsistent.data(), inconsistent.size()), AicpuTransStatus::kOk);
        EXPECT_EQ(decoded.GetNodeDef().GetOp(), "Add");
        EXPECT_EQ(CpuKernelUtils::CreateNodeDefFromPayload(reinterpret_cast<const char*>(inconsistent.data()),
                                                           inconsistent.size()),
                  nullptr);
    }
    EXPECT_EQ(CpuKernelUtils::CreateNodeDefFromPayload(nullptr, 0), nullptr);
    const char invalid_pb[] = {0};
    EXPECT_EQ(CpuKernelUtils::CreateNodeDefFromPayload(invalid_pb, sizeof(invalid_pb)), nullptr);
    EXPECT_FALSE(CpuKernelUtils::AddNodeDefIntAttr(nullptr, "wait_id", 0));
}

TEST(NodeDefPayloadTest, KeepsExistingRuntimeAttrAndRetainsAppendedTensorViews)
{
    AicpuNodeDefTransport source;
    auto& tree = source.MutableNodeDef();
    tree.SetOp("Add");
    AicpuTransAttrValueInfo value;
    value.SetI(7);
    auto& existing = tree.AddAttr();
    existing.SetKey("wait_id");
    existing.SetValue(value);
    auto& list = tree.AddAttr();
    list.SetKey("tensors");

    std::vector<uint8_t> bytes;
    ASSERT_EQ(source.Serialize(bytes), AicpuTransStatus::kOk);
    auto node = CpuKernelUtils::CreateNodeDefFromPayload(reinterpret_cast<const char*>(bytes.data()), bytes.size());
    ASSERT_NE(node, nullptr);
    ASSERT_TRUE(CpuKernelUtils::AddNodeDefIntAttr(node.get(), "wait_id", 12));
    ASSERT_TRUE(CpuKernelUtils::AddNodeDefIntAttr(node.get(), "wait_type", 3));
    const auto attrs = node->Attrs();
    ASSERT_EQ(attrs.count("wait_id"), 1U);
    ASSERT_EQ(attrs.count("wait_type"), 1U);
    ASSERT_EQ(attrs.count("tensors"), 1U);
    EXPECT_EQ(attrs.at("wait_id")->GetInt(), 7);
    EXPECT_EQ(attrs.at("wait_type")->GetInt(), 3);

    const auto& tensors = attrs.at("tensors");
    auto first = tensors->AddListTensor();
    ASSERT_NE(first, nullptr);
    first->SetDataSize(16);
    for (int i = 0; i < 16; ++i) {
        ASSERT_NE(tensors->AddListTensor(), nullptr);
    }
    node.reset();
    EXPECT_EQ(first->GetDataSize(), 16U);
    first->SetDataSize(32);
    ASSERT_EQ(tensors->ListTensorSize(), 17);
    const auto views = tensors->GetListTensor();
    ASSERT_EQ(views.size(), 17U);
    EXPECT_EQ(views.front().GetDataSize(), 32U);
}

std::shared_ptr<aicpu::NodeDef> DecodeNativeNode(AicpuNodeDefTransport& source)
{
    std::vector<uint8_t> bytes;
    const auto status = source.Serialize(bytes);
    EXPECT_EQ(status, AicpuTransStatus::kOk);
    if (status != AicpuTransStatus::kOk) {
        return nullptr;
    }
    return CpuKernelUtils::CreateNodeDefFromPayload(reinterpret_cast<const char*>(bytes.data()), bytes.size());
}

std::shared_ptr<aicpu::NodeDef> MakeNativeIoNode()
{
    AicpuNodeDefTransport source;
    auto& tree = source.MutableNodeDef();
    tree.SetOp("Copy");
    AicpuTransTensorShapeInfo shape;
    shape.SetDims({2, 3});
    auto& input = tree.AddInput();
    input.SetName("x");
    input.SetTensorType(aicpu::DT_INT32);
    input.SetTensorShape(shape);
    tree.AddOutput().SetTensorShape(shape);
    return DecodeNativeNode(source);
}

TEST(NodeDefPayloadTest, ReadsNativeInputTensors)
{
    auto node = MakeNativeIoNode();
    ASSERT_NE(node, nullptr);
    node->SetOpType("RenamedCopy");
    EXPECT_EQ(node->GetOpType(), "RenamedCopy");
    EXPECT_EQ(node->InputsSize(), 1);
    EXPECT_EQ(node->OutputsSize(), 1);
    EXPECT_EQ(node->MutableInputs(-1), nullptr);
    auto x = node->MutableInputs(0);
    ASSERT_NE(x, nullptr);
    EXPECT_EQ(CpuKernelUtils::GetTensorName(x.get()), "x");
    EXPECT_EQ(x->NumElements(), 6);
    EXPECT_EQ(x->CalcDataSizeByShape(), 24);
}

TEST(NodeDefPayloadTest, UpdatesNativeOutputTensors)
{
    auto node = MakeNativeIoNode();
    ASSERT_NE(node, nullptr);
    EXPECT_EQ(node->MutableOutputs(1), nullptr);
    auto x = node->MutableInputs(0);
    auto y = node->MutableOutputs(0);
    ASSERT_NE(x, nullptr);
    ASSERT_NE(y, nullptr);
    std::vector<int32_t> data(6);
    y->SetData(data.data());
    y->SetDataSize(24);
    y->SetDataType(aicpu::DT_INT32);
    CpuKernelUtils::SetTensorName("y", y);
    auto out_shape = y->GetTensorShape();
    ASSERT_NE(out_shape, nullptr);
    out_shape->SetFormat(aicpu::FORMAT_ND);
    out_shape->SetUnknownRank(true);
    out_shape->SetDimSizes({-1, 3});
    auto other_view = node->MutableOutputs(0);
    ASSERT_NE(other_view, nullptr);
    EXPECT_EQ(other_view->GetData(), data.data());
    EXPECT_EQ(other_view->GetDataSize(), 24U);
    EXPECT_EQ(other_view->GetDataType(), aicpu::DT_INT32);
    EXPECT_EQ(CpuKernelUtils::GetTensorName(other_view.get()), "y");
    EXPECT_EQ(other_view->CalcDataSizeByShape(), -1);
    EXPECT_EQ(out_shape->GetDims(), 2);
    EXPECT_EQ(out_shape->GetDimSize(1), 3);
    EXPECT_EQ(out_shape->GetDimSize(-1), 0);
    EXPECT_EQ(out_shape->NumElements(), -1);
    EXPECT_EQ(out_shape->GetFormat(), aicpu::FORMAT_ND);
    EXPECT_TRUE(out_shape->GetUnknownRank());
    ASSERT_TRUE(y->SetTensorShape(x->GetTensorShape().get()));
    EXPECT_EQ(other_view->NumElements(), 6);
}

std::shared_ptr<aicpu::NodeDef> MakeNativeAttrNode()
{
    AicpuNodeDefTransport source;
    auto& entry = source.MutableNodeDef().AddAttr();
    entry.SetKey("value");
    return DecodeNativeNode(source);
}

TEST(NodeDefPayloadTest, RejectsUnsupportedNodeConstruction)
{
    auto node = MakeNativeAttrNode();
    ASSERT_NE(node, nullptr);
    const auto attrs = node->Attrs();
    ASSERT_EQ(attrs.count("value"), 1U);
    const auto& value = attrs.at("value");
    std::string output = "unchanged";
    EXPECT_FALSE(node->SerializeToString(output));
    EXPECT_EQ(output, "unchanged");
    EXPECT_FALSE(node->ParseFromString({}));
    EXPECT_EQ(node->AddInputs(), nullptr);
    EXPECT_EQ(node->AddOutputs(), nullptr);
    EXPECT_FALSE(node->AddAttrs("other", value.get()));
    EXPECT_EQ(node->Attrs().count("other"), 0U);
}

TEST(NodeDefPayloadTest, UpdatesNativeScalarAndListAttrs)
{
    auto node = MakeNativeAttrNode();
    ASSERT_NE(node, nullptr);
    const auto attrs = node->Attrs();
    ASSERT_EQ(attrs.count("value"), 1U);
    const auto& value = attrs.at("value");
    value->SetString("name");
    EXPECT_EQ(value->GetString(), "name");
    value->AddListString("alpha");
    EXPECT_TRUE(value->GetString().empty());
    EXPECT_EQ(value->GetListString(), (std::vector<std::string>{"alpha"}));
    EXPECT_EQ(value->ListStringSize(), 1);
    value->AddListInt(-1);
    EXPECT_EQ(value->GetListInt(), (std::vector<int64_t>{-1}));
    EXPECT_EQ(value->ListIntSize(), 1);
    value->SetFloat(1.25F);
    EXPECT_FLOAT_EQ(value->GetFloat(), 1.25F);
    value->AddListFloat(-0.5F);
    EXPECT_EQ(value->GetListFloat(), (std::vector<float>{-0.5F}));
    EXPECT_EQ(value->ListFloatSize(), 1);
    value->SetBool(true);
    EXPECT_TRUE(value->GetBool());
    value->AddListBool(false);
    EXPECT_EQ(value->GetListBool(), (std::vector<bool>{false}));
    EXPECT_EQ(value->ListBoolSize(), 1);
    value->SetDataType(aicpu::DT_FLOAT);
    EXPECT_EQ(value->GetDataType(), aicpu::DT_FLOAT);
    value->AddListDataType(aicpu::DT_INT32);
    EXPECT_EQ(value->GetListDataType(), (std::vector<aicpu::DataType>{aicpu::DT_INT32}));
    EXPECT_EQ(value->ListDataTypeSize(), 1);
    value->SetListListInt({{}, {-1, 2}});
    EXPECT_EQ(value->GetListListInt(), (std::vector<std::vector<int64_t>>{{}, {-1, 2}}));
}

TEST(NodeDefPayloadTest, CopiesNativeShapeAndTensorAttrs)
{
    auto node = MakeNativeAttrNode();
    ASSERT_NE(node, nullptr);
    const auto attrs = node->Attrs();
    ASSERT_EQ(attrs.count("value"), 1U);
    const auto& value = attrs.at("value");
    auto shape = CpuKernelUtils::CreateTensorShape();
    ASSERT_NE(shape, nullptr);
    shape->SetDimSizes({4});
    ASSERT_TRUE(value->SetTensorShape(shape.get()));
    ASSERT_NE(value->GetTensorShape(), nullptr);
    EXPECT_EQ(value->GetTensorShape()->GetDimSizes(), (std::vector<int64_t>{4}));
    EXPECT_EQ(value->SetListTensorShape({nullptr, shape.get()}), 1U);
    ASSERT_NE(value->AddListTensorShape(), nullptr);
    EXPECT_EQ(value->ListTensorShapeSize(), 3);
    const auto shapes = value->GetListTensorShape();
    ASSERT_EQ(shapes.size(), 3U);
    EXPECT_EQ(shapes.at(1).GetDimSizes(), (std::vector<int64_t>{4}));

    auto tensor = CpuKernelUtils::CreateTensor();
    ASSERT_NE(tensor, nullptr);
    ASSERT_TRUE(tensor->SetTensorShape(shape.get()));
    tensor->SetDataSize(16);
    ASSERT_TRUE(value->SetTensor(tensor.get()));
    EXPECT_FALSE(value->SetTensor(nullptr));
    ASSERT_NE(value->GetTensor(), nullptr);
    EXPECT_EQ(value->GetTensor()->GetDataSize(), 16U);
    EXPECT_EQ(value->SetListTensor({nullptr, tensor.get()}), 1U);
    const auto tensors = value->GetListTensor();
    ASSERT_EQ(tensors.size(), 2U);
    EXPECT_EQ(tensors.at(1).GetDataSize(), 16U);
}
TEST(NodeDefPayloadTest, RepeatedAttrKeysResolveToLastValueAndRuntimeAttrIsRetained)
{
    AicpuNodeDefTransport source;
    auto& tree = source.MutableNodeDef();
    tree.SetOp("Add");
    for (int64_t n : {1, 2}) {
        AicpuTransAttrValueInfo v;
        v.SetI(n);
        auto& entry = tree.AddAttr();
        entry.SetKey("value");
        entry.SetValue(v);
    }
    std::vector<uint8_t> bytes;
    ASSERT_EQ(source.Serialize(bytes), AicpuTransStatus::kOk);
    auto node = CpuKernelUtils::CreateNodeDefFromPayload(reinterpret_cast<const char*>(bytes.data()), bytes.size());
    ASSERT_NE(node, nullptr);
    ASSERT_TRUE(CpuKernelUtils::AddNodeDefIntAttr(node.get(), "value", 9));
    ASSERT_TRUE(CpuKernelUtils::AddNodeDefIntAttr(node.get(), "wait_id", 4));
    ASSERT_TRUE(CpuKernelUtils::AddNodeDefIntAttr(node.get(), "wait_id", 5));
    auto attrs = node->Attrs();
    ASSERT_EQ(attrs.size(), 2U);
    EXPECT_EQ(attrs.at("value")->GetInt(), 2);
    EXPECT_EQ(attrs.at("wait_id")->GetInt(), 4);
}

TEST(NodeDefPayloadTest, MinimumNodeDefMatchesV5Golden)
{
    const std::vector<uint8_t> expected = {0x01, 0x56, 0x44, 0x4e, 0x05, 0x00, 0x10, 0x00, 0x19, 0x00, 0x00, 0x00, 0x01,
                                           0x00, 0x00, 0x00, 0x01, 0x00, 0x06, 0x01, 0x01, 0x03, 0x41, 0x64, 0x64};
    AicpuNodeDefTransport source;
    source.MutableNodeDef().SetOp("Add");
    std::vector<uint8_t> bytes;
    ASSERT_EQ(source.Serialize(bytes), AicpuTransStatus::kOk);
    EXPECT_EQ(bytes, expected);
    auto node = CpuKernelUtils::CreateNodeDefFromPayload(reinterpret_cast<const char*>(expected.data()),
                                                         expected.size());
    ASSERT_NE(node, nullptr);
    EXPECT_EQ(node->GetOpType(), "Add");
    EXPECT_EQ(node->InputsSize(), 0);
    EXPECT_EQ(node->OutputsSize(), 0);
    EXPECT_TRUE(node->Attrs().empty());
}
} // namespace
