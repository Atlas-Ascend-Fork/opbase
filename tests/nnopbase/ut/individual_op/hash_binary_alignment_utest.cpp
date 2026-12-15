/**
 * Copyright (c) 2026 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <tuple>
#include "gtest/gtest.h"
#include "indv_hash.h"

namespace {
/*
 * Regression for the implicit 8-byte alignment requirement of NnopbaseHashBinary:
 * the same byte content must hash identically from an aligned buffer and from a
 * legally unaligned offset. The misaligned load itself is only observable with
 * -fsanitize=undefined (alignment check enabled), so these cases are also a
 * hash-equivalence guard in regular UT runs.
 */
class HashBinaryAlignmentTest : public testing::TestWithParam<std::tuple<size_t, size_t>> {};

TEST_P(HashBinaryAlignmentTest, IdenticalBytesHashIdenticallyAtAnyOffset)
{
    const size_t length = std::get<0>(GetParam());
    const size_t offset = std::get<1>(GetParam());
    alignas(uint64_t) std::array<unsigned char, 64> aligned{};
    alignas(uint64_t) std::array<unsigned char, 72> shifted{};
    for (size_t i = 0; i < aligned.size(); ++i) {
        aligned[i] = static_cast<unsigned char>((i * 17U + 11U) & 0xffU);
    }
    std::memcpy(shifted.data() + offset, aligned.data(), length);
    EXPECT_EQ(NnopbaseHashBinary(shifted.data() + offset, length), NnopbaseHashBinary(aligned.data(), length));
}

INSTANTIATE_TEST_SUITE_P(ByteAddresses, HashBinaryAlignmentTest,
                         testing::Combine(testing::Values(0U, 1U, 7U, 8U, 9U, 16U, 31U, 32U),
                                          testing::Values(0U, 1U, 2U, 7U)));

TEST(HashBinaryContentTest, ChangedFullBlockChangesHash)
{
    alignas(uint64_t) std::array<unsigned char, 16> original{};
    alignas(uint64_t) std::array<unsigned char, 16> changed{};
    for (size_t i = 0; i < original.size(); ++i) {
        original[i] = static_cast<unsigned char>(i + 3U);
    }
    changed = original;
    changed[7] ^= 0x80U;
    EXPECT_NE(NnopbaseHashBinary(original.data(), original.size()), NnopbaseHashBinary(changed.data(), changed.size()));
}
} // namespace
