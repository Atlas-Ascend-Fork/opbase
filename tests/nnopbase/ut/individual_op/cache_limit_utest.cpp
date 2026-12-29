/**
 * Copyright (c) 2026 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */
#include <cstdlib>
#include <limits>
#include <string>
#include "gtest/gtest.h"
#include "common_utils.h"
#define private public
#include "executor/indv_args_pool.h"
#undef private

namespace {
class ScopedCacheLimitEnv {
public:
    explicit ScopedCacheLimitEnv(const char* name) : name_(name)
    {
        const char* value = std::getenv(name);
        if (value != nullptr) {
            existed_ = true;
            value_ = value;
        }
    }

    ~ScopedCacheLimitEnv()
    {
        if (existed_) {
            setenv(name_.c_str(), value_.c_str(), 1);
        } else {
            unsetenv(name_.c_str());
        }
    }

    ScopedCacheLimitEnv(const ScopedCacheLimitEnv&) = delete;
    ScopedCacheLimitEnv& operator=(const ScopedCacheLimitEnv&) = delete;

private:
    std::string name_;
    std::string value_;
    bool existed_{false};
};
} // namespace

TEST(AclnnCacheLimitParserTest, AcceptsPureDecimalDigits)
{
    const std::string maxValue = std::to_string(std::numeric_limits<long long>::max());
    EXPECT_EQ(op::internal::ParseAclnnCacheLimit("0", 10000U), 0U);
    EXPECT_EQ(op::internal::ParseAclnnCacheLimit("10", 10000U), 10U);
    EXPECT_EQ(op::internal::ParseAclnnCacheLimit("10000000", 10000U), 10000000U);
    EXPECT_EQ(op::internal::ParseAclnnCacheLimit(maxValue.c_str(), 10000U),
              static_cast<size_t>(std::numeric_limits<long long>::max()));
}

TEST(AclnnCacheLimitParserTest, AcceptsLeadingWhitespaceAndPlusSign)
{
    EXPECT_EQ(op::internal::ParseAclnnCacheLimit(" 50", 10000U), 50U);
    EXPECT_EQ(op::internal::ParseAclnnCacheLimit("+20", 10000U), 20U);
}

TEST(AclnnCacheLimitParserTest, UnsetReturnsDefault)
{
    EXPECT_EQ(op::internal::ParseAclnnCacheLimit(nullptr, 10000U), 10000U);
    EXPECT_EQ(op::internal::ParseAclnnCacheLimit(nullptr, 1U), 1U);
}

TEST(AclnnCacheLimitParserTest, RejectsNonDigitInputAndFallsBackToDefault)
{
    const char* const invalidValues[] = {
        "",
        " ",
        "-1",
        "-100",
        "0abc",
        "123xyz",
        "50 ",
        "0x10",
        "1.5",
        "1e3",
        "abc",
        "9223372036854775808",
        "999999999999999999999999",
    };
    for (const char* value : invalidValues) {
        EXPECT_EQ(op::internal::ParseAclnnCacheLimit(value, 10000U), 10000U) << "input: [" << value << "]";
    }
}

TEST(AclnnCacheLimitArgsPoolTest, InvalidEnvFallsBackToDefaultLimit)
{
    ScopedCacheLimitEnv guard("ACLNN_CACHE_LIMIT");
    const char* const invalidValues[] = {"-1", "-100", "0abc", "123xyz", "50 ", "", "9223372036854775808"};
    for (const char* value : invalidValues) {
        setenv("ACLNN_CACHE_LIMIT", value, 1);
        EXPECT_EQ(nnopbase::ArgsPool::GetCacheSizeLimit(), 10000U) << "input: [" << value << "]";
    }
}

TEST(AclnnCacheLimitArgsPoolTest, ValidEnvIsApplied)
{
    ScopedCacheLimitEnv guard("ACLNN_CACHE_LIMIT");
    setenv("ACLNN_CACHE_LIMIT", "10", 1);
    EXPECT_EQ(nnopbase::ArgsPool::GetCacheSizeLimit(), 10U);
    setenv("ACLNN_CACHE_LIMIT", "0", 1);
    EXPECT_EQ(nnopbase::ArgsPool::GetCacheSizeLimit(), 0U);
    setenv("ACLNN_CACHE_LIMIT", " 50", 1);
    EXPECT_EQ(nnopbase::ArgsPool::GetCacheSizeLimit(), 50U);
    setenv("ACLNN_CACHE_LIMIT", "+20", 1);
    EXPECT_EQ(nnopbase::ArgsPool::GetCacheSizeLimit(), 20U);
    unsetenv("ACLNN_CACHE_LIMIT");
    EXPECT_EQ(nnopbase::ArgsPool::GetCacheSizeLimit(), 10000U);
}
