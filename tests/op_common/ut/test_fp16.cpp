/**
 * Copyright (c) 2025 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */
#include <cmath>
#include <limits>
#include <gtest/gtest.h>
#include "op_common/op_host/util/fp16.h"

using Ops::Base::fp16_t;

TEST(TestHostFp16, WidenSignedInfinities)
{
    for (uint16_t bits : {0x7C00U, 0xFC00U}) {
        const fp16_t value(bits);
        const float asFloat = static_cast<float>(value);
        const double asDouble = static_cast<double>(value);
        EXPECT_TRUE(std::isinf(asFloat));
        EXPECT_TRUE(std::isinf(asDouble));
        EXPECT_EQ(std::signbit(asFloat), bits == 0xFC00U);
        EXPECT_EQ(std::signbit(asDouble), bits == 0xFC00U);
    }
}

TEST(TestHostFp16, WidenAllNaNEncodings)
{
    unsigned mismatches = 0;
    for (uint16_t sign : {0U, 0x8000U}) {
        for (uint16_t fraction = 1; fraction < 1024; ++fraction) {
            const fp16_t value(static_cast<uint16_t>(sign | 0x7C00U | fraction));
            const float asFloat = static_cast<float>(value);
            const double asDouble = static_cast<double>(value);
            mismatches += !std::isnan(asFloat) || !std::isnan(asDouble) || std::signbit(asFloat) != (sign != 0) ||
                          std::signbit(asDouble) != (sign != 0);
        }
    }
    EXPECT_EQ(mismatches, 0U);
}

TEST(TestHostFp16, WidenEveryFiniteEncodingExactly)
{
    unsigned mismatches = 0;
    for (uint32_t bits = 0; bits <= 0xFFFFU; ++bits) {
        const int exponent = (bits >> 10) & 31;
        const int fraction = bits & 1023;
        if (exponent == 31) {
            continue;
        }
        double expected = exponent == 0 ? std::ldexp(static_cast<double>(fraction), -24) :
                                          std::ldexp(static_cast<double>(1024 + fraction), exponent - 25);
        if ((bits & 0x8000U) != 0) {
            expected = -expected;
        }
        const fp16_t value(static_cast<uint16_t>(bits));
        const float asFloat = static_cast<float>(value);
        const double asDouble = static_cast<double>(value);
        mismatches += asFloat != expected || asDouble != expected || std::signbit(asFloat) != std::signbit(expected) ||
                      std::signbit(asDouble) != std::signbit(expected);
    }
    EXPECT_EQ(mismatches, 0U);
}
