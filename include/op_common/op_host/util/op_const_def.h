/**
 * Copyright (c) 2026 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */

/*!
 * \file op_const_def.h
 * \brief npu arch / data type constants definition
 *
 * 常量代数机制：为演进型枚举提供与源仓成员同名同值的编译期常量。
 * 算子代码一律引用 Ops::Base::X（同名同值，类型即源仓枚举类型），
 * 不再依赖 metadef/runtime 头文件中的枚举成员名，老版本周边仓头亦可编译。
 * 值来源：metadef graph/c_types.h、runtime acl/acl_base_rt.h（同名同值义务，
 * 新增成员须经源仓需求单协同确认）。
 */

#ifndef OP_COMMON_OP_HOST_UTIL_OP_CONST_DEF_H
#define OP_COMMON_OP_HOST_UTIL_OP_CONST_DEF_H

#include "platform/soc_spec.h"
#include "graph/types.h"
#include "acl/acl_base_rt.h"

namespace Ops {
namespace Base {
// ===== NpuArch 常量（30 值 + DAV_RESV）=====
constexpr ::NpuArch DAV_1001 = static_cast<::NpuArch>(1001);
constexpr ::NpuArch DAV_1002 = static_cast<::NpuArch>(1002);
constexpr ::NpuArch DAV_1003 = static_cast<::NpuArch>(1003);
constexpr ::NpuArch DAV_1004 = static_cast<::NpuArch>(1004);
constexpr ::NpuArch DAV_1999 = static_cast<::NpuArch>(1999);
constexpr ::NpuArch DAV_2002 = static_cast<::NpuArch>(2002);
constexpr ::NpuArch DAV_2003 = static_cast<::NpuArch>(2003);
constexpr ::NpuArch DAV_2004 = static_cast<::NpuArch>(2004);
constexpr ::NpuArch DAV_2006 = static_cast<::NpuArch>(2006);
constexpr ::NpuArch DAV_2102 = static_cast<::NpuArch>(2102);
constexpr ::NpuArch DAV_2103 = static_cast<::NpuArch>(2103);
constexpr ::NpuArch DAV_2104 = static_cast<::NpuArch>(2104);
constexpr ::NpuArch DAV_2201 = static_cast<::NpuArch>(2201);
constexpr ::NpuArch DAV_3002 = static_cast<::NpuArch>(3002);
constexpr ::NpuArch DAV_3003 = static_cast<::NpuArch>(3003);
constexpr ::NpuArch DAV_3004 = static_cast<::NpuArch>(3004);
constexpr ::NpuArch DAV_3102 = static_cast<::NpuArch>(3102);
constexpr ::NpuArch DAV_3103 = static_cast<::NpuArch>(3103);
constexpr ::NpuArch DAV_3113 = static_cast<::NpuArch>(3113);
constexpr ::NpuArch DAV_3502 = static_cast<::NpuArch>(3502);
constexpr ::NpuArch DAV_3505 = static_cast<::NpuArch>(3505);
constexpr ::NpuArch DAV_3510 = static_cast<::NpuArch>(3510);
constexpr ::NpuArch DAV_3801 = static_cast<::NpuArch>(3801);
constexpr ::NpuArch DAV_5101 = static_cast<::NpuArch>(5101);
constexpr ::NpuArch DAV_5102 = static_cast<::NpuArch>(5102);
constexpr ::NpuArch DAV_5161 = static_cast<::NpuArch>(5161);
constexpr ::NpuArch DAV_5162 = static_cast<::NpuArch>(5162);
constexpr ::NpuArch DAV_9201 = static_cast<::NpuArch>(9201);
constexpr ::NpuArch DAV_9202 = static_cast<::NpuArch>(9202);
constexpr ::NpuArch DAV_9301 = static_cast<::NpuArch>(9301);
constexpr ::NpuArch DAV_RESV = static_cast<::NpuArch>(0xFFFF);

// ===== ge::DataType 常量（43 值 + DT_MAX 哨兵，值 5 为历史空洞，值源 metadef graph/c_types.h）=====
constexpr ge::DataType DT_FLOAT = static_cast<ge::DataType>(0);
constexpr ge::DataType DT_FLOAT16 = static_cast<ge::DataType>(1);
constexpr ge::DataType DT_INT8 = static_cast<ge::DataType>(2);
constexpr ge::DataType DT_INT32 = static_cast<ge::DataType>(3);
constexpr ge::DataType DT_UINT8 = static_cast<ge::DataType>(4);
// 值 5 为历史空洞，无成员
constexpr ge::DataType DT_INT16 = static_cast<ge::DataType>(6);
constexpr ge::DataType DT_UINT16 = static_cast<ge::DataType>(7);
constexpr ge::DataType DT_UINT32 = static_cast<ge::DataType>(8);
constexpr ge::DataType DT_INT64 = static_cast<ge::DataType>(9);
constexpr ge::DataType DT_UINT64 = static_cast<ge::DataType>(10);
constexpr ge::DataType DT_DOUBLE = static_cast<ge::DataType>(11);
constexpr ge::DataType DT_BOOL = static_cast<ge::DataType>(12);
constexpr ge::DataType DT_STRING = static_cast<ge::DataType>(13);
constexpr ge::DataType DT_DUAL_SUB_INT8 = static_cast<ge::DataType>(14);
constexpr ge::DataType DT_DUAL_SUB_UINT8 = static_cast<ge::DataType>(15);
constexpr ge::DataType DT_COMPLEX64 = static_cast<ge::DataType>(16);
constexpr ge::DataType DT_COMPLEX128 = static_cast<ge::DataType>(17);
constexpr ge::DataType DT_QINT8 = static_cast<ge::DataType>(18);
constexpr ge::DataType DT_QINT16 = static_cast<ge::DataType>(19);
constexpr ge::DataType DT_QINT32 = static_cast<ge::DataType>(20);
constexpr ge::DataType DT_QUINT8 = static_cast<ge::DataType>(21);
constexpr ge::DataType DT_QUINT16 = static_cast<ge::DataType>(22);
constexpr ge::DataType DT_RESOURCE = static_cast<ge::DataType>(23);
constexpr ge::DataType DT_STRING_REF = static_cast<ge::DataType>(24);
constexpr ge::DataType DT_DUAL = static_cast<ge::DataType>(25);
constexpr ge::DataType DT_VARIANT = static_cast<ge::DataType>(26);
constexpr ge::DataType DT_BF16 = static_cast<ge::DataType>(27);
constexpr ge::DataType DT_UNDEFINED = static_cast<ge::DataType>(28);
constexpr ge::DataType DT_INT4 = static_cast<ge::DataType>(29);
constexpr ge::DataType DT_UINT1 = static_cast<ge::DataType>(30);
constexpr ge::DataType DT_INT2 = static_cast<ge::DataType>(31);
constexpr ge::DataType DT_UINT2 = static_cast<ge::DataType>(32);
constexpr ge::DataType DT_COMPLEX32 = static_cast<ge::DataType>(33);
constexpr ge::DataType DT_HIFLOAT8 = static_cast<ge::DataType>(34);
constexpr ge::DataType DT_FLOAT8_E5M2 = static_cast<ge::DataType>(35);
constexpr ge::DataType DT_FLOAT8_E4M3FN = static_cast<ge::DataType>(36);
constexpr ge::DataType DT_FLOAT8_E8M0 = static_cast<ge::DataType>(37);
constexpr ge::DataType DT_FLOAT6_E3M2 = static_cast<ge::DataType>(38);
constexpr ge::DataType DT_FLOAT6_E2M3 = static_cast<ge::DataType>(39);
constexpr ge::DataType DT_FLOAT4_E2M1 = static_cast<ge::DataType>(40);
constexpr ge::DataType DT_FLOAT4_E1M2 = static_cast<ge::DataType>(41);
constexpr ge::DataType DT_HIFLOAT4 = static_cast<ge::DataType>(42);
constexpr ge::DataType DT_HIFLOAT4_SCALE = static_cast<ge::DataType>(43);
// 计数哨兵：随最大值成员同步 +1（data_type_utils 数组上界在用）
constexpr ge::DataType DT_MAX = static_cast<ge::DataType>(44);

// ===== aclDataType 常量（30 值，值源 runtime acl/acl_base_rt.h）=====
constexpr ::aclDataType ACL_DT_UNDEFINED = static_cast<::aclDataType>(-1);
constexpr ::aclDataType ACL_FLOAT = static_cast<::aclDataType>(0);
constexpr ::aclDataType ACL_FLOAT16 = static_cast<::aclDataType>(1);
constexpr ::aclDataType ACL_INT8 = static_cast<::aclDataType>(2);
constexpr ::aclDataType ACL_INT32 = static_cast<::aclDataType>(3);
constexpr ::aclDataType ACL_UINT8 = static_cast<::aclDataType>(4);
constexpr ::aclDataType ACL_INT16 = static_cast<::aclDataType>(6);
constexpr ::aclDataType ACL_UINT16 = static_cast<::aclDataType>(7);
constexpr ::aclDataType ACL_UINT32 = static_cast<::aclDataType>(8);
constexpr ::aclDataType ACL_INT64 = static_cast<::aclDataType>(9);
constexpr ::aclDataType ACL_UINT64 = static_cast<::aclDataType>(10);
constexpr ::aclDataType ACL_DOUBLE = static_cast<::aclDataType>(11);
constexpr ::aclDataType ACL_BOOL = static_cast<::aclDataType>(12);
constexpr ::aclDataType ACL_STRING = static_cast<::aclDataType>(13);
constexpr ::aclDataType ACL_COMPLEX64 = static_cast<::aclDataType>(16);
constexpr ::aclDataType ACL_COMPLEX128 = static_cast<::aclDataType>(17);
constexpr ::aclDataType ACL_BF16 = static_cast<::aclDataType>(27);
constexpr ::aclDataType ACL_INT4 = static_cast<::aclDataType>(29);
constexpr ::aclDataType ACL_UINT1 = static_cast<::aclDataType>(30);
constexpr ::aclDataType ACL_COMPLEX32 = static_cast<::aclDataType>(33);
constexpr ::aclDataType ACL_HIFLOAT8 = static_cast<::aclDataType>(34);
constexpr ::aclDataType ACL_FLOAT8_E5M2 = static_cast<::aclDataType>(35);
constexpr ::aclDataType ACL_FLOAT8_E4M3FN = static_cast<::aclDataType>(36);
constexpr ::aclDataType ACL_FLOAT8_E8M0 = static_cast<::aclDataType>(37);
constexpr ::aclDataType ACL_FLOAT6_E3M2 = static_cast<::aclDataType>(38);
constexpr ::aclDataType ACL_FLOAT6_E2M3 = static_cast<::aclDataType>(39);
constexpr ::aclDataType ACL_FLOAT4_E2M1 = static_cast<::aclDataType>(40);
constexpr ::aclDataType ACL_FLOAT4_E1M2 = static_cast<::aclDataType>(41);
constexpr ::aclDataType ACL_HIFLOAT4 = static_cast<::aclDataType>(42);
constexpr ::aclDataType ACL_HIFLOAT4_SCALE = static_cast<::aclDataType>(43);
} // namespace Base
} // namespace Ops
#endif // OP_COMMON_OP_HOST_UTIL_OP_CONST_DEF_H
