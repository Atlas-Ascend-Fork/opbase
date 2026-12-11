/**
 * Copyright (c) 2026 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */

#include <cstdint>
#include "gtest/gtest.h"
#include "opdev/op_cache_container.h"

namespace {
struct IteratorKey {
    int id = 0;
    virtual ~IteratorKey() = default;
};

struct IteratorValue : IteratorKey, op::internal::ListHead, op::internal::HlistNode {};

struct IteratorHash {
    size_t operator()(const IteratorKey& key) const { return static_cast<size_t>(key.id); }
};

struct IteratorEqual {
    bool operator()(const IteratorKey& first, const IteratorKey& second) const { return first.id == second.id; }
};

using IteratorCache = op::internal::OpCacheContainer<IteratorKey, IteratorValue, IteratorHash, IteratorEqual>;

void InsertValues(IteratorCache& cache)
{
    ASSERT_TRUE(cache.init(8));
    for (int id = 1; id <= 3; ++id) {
        IteratorValue value;
        value.id = id;
        ASSERT_TRUE(cache.insert(value).second);
    }
}
} // namespace

TEST(TestOpCacheIterator, ReverseCopyKeepsTraversalDirection)
{
    IteratorCache cache;
    InsertValues(cache);
    auto original = cache.rbegin();
    ++original;
    ASSERT_EQ(original->id, 2);
    auto copied(original);
    EXPECT_TRUE(copied == original);
    // One step from the middle keeps both the baseline and fixed iterators on real value nodes.
    ++original;
    ++copied;
    EXPECT_EQ(original->id, 3);
    EXPECT_EQ(copied->id, 3);
    EXPECT_TRUE(copied == original);
}

TEST(TestOpCacheIterator, ReversePostincrementReturnKeepsTraversalDirection)
{
    IteratorCache cache;
    InsertValues(cache);
    auto current = cache.rbegin();
    ++current;
    ASSERT_EQ(current->id, 2);
    auto previous = current++;
    EXPECT_EQ(previous->id, 2);
    EXPECT_EQ(current->id, 3);
    ++previous;
    EXPECT_EQ(previous->id, 3);
    EXPECT_TRUE(previous == current);
}

TEST(TestOpCacheIterator, ForwardCopyKeepsTraversalDirection)
{
    IteratorCache cache;
    InsertValues(cache);
    auto original = cache.begin();
    ++original;
    ASSERT_EQ(original->id, 2);
    auto copied(original);
    ++original;
    ++copied;
    EXPECT_EQ(original->id, 1);
    EXPECT_EQ(copied->id, 1);
    EXPECT_TRUE(copied == original);
}

TEST(TestOpCacheIterator, ReverseCopyAssignmentRemainsCorrect)
{
    IteratorCache cache;
    InsertValues(cache);
    auto original = cache.rbegin();
    ++original;
    auto assigned = cache.begin();
    assigned = original;
    ++original;
    ++assigned;
    EXPECT_EQ(original->id, 3);
    EXPECT_EQ(assigned->id, 3);
    EXPECT_TRUE(assigned == original);
}

TEST(TestOpCacheIterator, EmptyEndCopyRemainsEqual)
{
    IteratorCache cache;
    ASSERT_TRUE(cache.init(8));
    auto end = cache.end();
    auto copied(end);
    EXPECT_TRUE(copied == cache.end());
    EXPECT_TRUE(cache.begin() == copied);
}
