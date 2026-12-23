/**
 * Copyright (c) 2026 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */

// AiCPU CC NodeDef 线格式标识。设备侧仅根据载荷的前四个字节判别格式。
#ifndef GE_FRAMEWORK_COMMON_AICPU_PARAM_FORMAT_H_
#define GE_FRAMEWORK_COMMON_AICPU_PARAM_FORMAT_H_

#include <cstddef>
#include <cstdint>

namespace ge {
constexpr int32_t kAicpuParamTlvVersion = 5;             // 跟随 AicpuWireSchema::kVersion
constexpr uint32_t kAicpuNodeDefWireMagic = 0x4E445601U; // CC NodeDef

// 载荷格式探测：以 wire magic 识别 TLV 载荷（小端首 4 字节比对）
inline bool IsAicpuTlvPayload(const uint8_t* data, const size_t size, const uint32_t magic)
{
    if ((data == nullptr) || (size < sizeof(uint32_t))) {
        return false;
    }
    const auto head = static_cast<uint32_t>(data[0]) | (static_cast<uint32_t>(data[1]) << 8U) |
                      (static_cast<uint32_t>(data[2]) << 16U) | (static_cast<uint32_t>(data[3]) << 24U);
    return head == magic;
}
} // namespace ge

#endif // GE_FRAMEWORK_COMMON_AICPU_PARAM_FORMAT_H_
