/**
 * Copyright (c) 2025 - 2026 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */

#include "opdev/fp16_t.h"
#include "opdev/float8_e4m3fn.h"
#include "opdev/float8_e5m2.h"
#include "opdev/float8_e8m0.h"
#include "opdev/float6_e3m2.h"
#include "opdev/float6_e2m3.h"
#include "opdev/float4_e2m1.h"
#include "opdev/float4_e1m2.h"
#include "gtest/gtest.h"

#define CHECK_FP16_TEST_RESULT(fp16Val, expectSign, expectExp, expectMan) \
    op::ExtractFP16(fp16Val.val, &actualSign, &actualExp, &actualMan);    \
    EXPECT_EQ(actualSign, expectSign);                                    \
    EXPECT_EQ(actualExp, expectExp);                                      \
    EXPECT_EQ(actualMan, expectMan);

using namespace op;

class TestFp16 : public testing::Test {};

TEST_F(TestFp16, InfNaN)
{
    uint16_t actualSign = 0;
    int16_t actualExp = 0;
    uint16_t actualMan = 0;
    // double
    fp16_t doubleInfMinus = static_cast<double>(65504);
    CHECK_FP16_TEST_RESULT(doubleInfMinus, 0u, 30, 0x7FF);
    fp16_t doubleInf = static_cast<double>(65520);
    EXPECT_EQ(doubleInf.val, 31744);
    fp16_t doubeInfPlus = static_cast<double>(100000.0);
    EXPECT_EQ(doubeInfPlus.val, 31744);
    fp16_t doubeInfInf = static_cast<double>(INFINITY);
    EXPECT_EQ(doubeInfInf.val, 31744);
    fp16_t doubeNan = static_cast<double>(NAN);
    EXPECT_EQ(doubeNan.val, 32767);

    // float
    fp16_t floatInfMinus = static_cast<double>(65504);
    CHECK_FP16_TEST_RESULT(floatInfMinus, 0u, 30, 0x7FF);
    fp16_t floatInf = static_cast<float>(65520);
    EXPECT_EQ(floatInf.val, 31744);
    fp16_t floatInfPlus = static_cast<float>(100000.0);
    EXPECT_EQ(floatInfPlus.val, 31744);
    fp16_t floatInfInf = static_cast<float>(INFINITY);
    EXPECT_EQ(floatInfInf.val, 31744);
    fp16_t floatNan = static_cast<float>(NAN);
    EXPECT_EQ(floatNan.val, 32767);

    // int32
    fp16_t int32InfMinus = static_cast<double>(65504);
    CHECK_FP16_TEST_RESULT(int32InfMinus, 0u, 30, 0x7FF);
    fp16_t int32Inf = static_cast<int32_t>(65520);
    EXPECT_EQ(int32Inf.val, 31744);
    fp16_t int32InfPlus = static_cast<int32_t>(100000.0);
    EXPECT_EQ(int32InfPlus.val, 31744);

    // int64
    fp16_t int64InfMinus = static_cast<double>(65504);
    CHECK_FP16_TEST_RESULT(int64InfMinus, 0u, 30, 0x7FF);
    fp16_t int64Inf = static_cast<int64_t>(65520);
    EXPECT_EQ(int64Inf.val, 31744);
    fp16_t int64InfPlus = static_cast<int64_t>(100000.0);
    EXPECT_EQ(int64InfPlus.val, 31744);
    fp16_t int64InfMinus2 = static_cast<int64_t>((int64_t)INT32_MIN - 1);
    EXPECT_EQ(int64InfMinus2.val, 64512);
    fp16_t int64Inf2 = static_cast<int64_t>((int64_t)INT32_MAX + 1);
    EXPECT_EQ(int64Inf2.val, 31744);

    // uint64
    fp16_t uint64Inf = static_cast<uint64_t>((uint64_t)UINT32_MAX + 1);
    EXPECT_EQ(uint64Inf.val, 31744);

    // uint16_t
    uint16_t uint16Val1 = 0x7C00;
    fp16_t uint16ToFp16Val1(uint16Val1);
    EXPECT_EQ(uint16ToFp16Val1.IsInf(), 1);
    float fp32Val1 = uint16ToFp16Val1.toFloat();
    EXPECT_TRUE(std::isinf(fp32Val1));
    double dbVal1 = uint16ToFp16Val1.toDouble();
    EXPECT_TRUE(std::isinf(dbVal1));

    uint16_t uint16Val2 = 0xFC00;
    fp16_t uint16ToFp16Val2(uint16Val2);
    EXPECT_EQ(uint16ToFp16Val2.IsInf(), -1);
    float fp32Val2 = uint16ToFp16Val2.toFloat();
    EXPECT_TRUE(std::isinf(fp32Val2));
    double dbVal2 = uint16ToFp16Val2.toDouble();
    EXPECT_TRUE(std::isinf(dbVal2));

    uint16_t uint16Val3 = 0x7C01;
    fp16_t uint16ToFp16Val3(uint16Val3);
    EXPECT_EQ(uint16ToFp16Val3.IsInf(), 0);
    float fp32Val3 = uint16ToFp16Val3.toFloat();
    EXPECT_TRUE(std::isnan(fp32Val3));
    double dbVal3 = uint16ToFp16Val3.toDouble();
    EXPECT_TRUE(std::isnan(dbVal3));
}

TEST_F(TestFp16, FormatToString)
{
    fp16_t val = 8.1;
    fp16_t val2 = 9.5;
    fp16_t midVal = 35500;
    fp16_t largeVal = 65500.0;
    double doubleVal = val.toDouble();
    int8_t int8Val = val.toInt8();
    int8_t midInt8Val = midVal.toInt8();
    int8_t largeInt8Val = largeVal.toInt8();
    uint8_t uint8Val = val.toUInt8();
    int16_t int16Val = val.toInt16();
    int16_t midInt16Val = midVal.toInt16();
    int16_t largeInt16Val = largeVal.toInt16();
    uint16_t uint16Val = val.toUInt16();
    int32_t int32Val = val.toInt32();
    uint32_t uint32Val = val.toUInt32();
    uint32_t largeUint32Val = largeVal.toUInt32();
    fp16_t addVal = val + val;
    fp16_t mulVal = val * val;
    fp16_t divVal = val / val;
    fp16_t subVal = val - val;
    divVal = val / val2;
    divVal = val2 / val;
    divVal = val2 / fp16_t(0);
    divVal = fp16_t(0) / val;
    divVal = fp16_t(0);
    divVal += val;
    divVal -= val2;
    divVal *= fp16_t(1.0);
    divVal /= fp16_t(1.0);
    fp16_t int8ToFp16 = int8Val;
    fp16_t uin8ToFp16 = uint8Val;
    fp16_t int16ToFp16 = int16Val;
    fp16_t largeInt16ToFp16 = largeInt16Val;
    fp16_t uint16ToFp16 = uint16Val;
    fp16_t int32ToFp16 = int32Val;
    fp16_t uint32ToFp16 = uint32Val;
    fp16_t largeUint32ToFp16 = largeUint32Val;
    fp16_t resVal = val;
    resVal = largeVal;
    uint16_t uValue = 1;
    resVal = uValue;
    uValue = -1;
    resVal = uValue;
    uValue = 0;
    resVal = uValue;

    EXPECT_EQ(uint32Val, 8);
    EXPECT_TRUE(fp16_t(3.2) > fp16_t(3.1));
    EXPECT_TRUE(fp16_t(3.2) < fp16_t(3.3));
    EXPECT_TRUE(fp16_t(3.2) <= fp16_t(3.3));
    EXPECT_TRUE(fp16_t(3.2) != fp16_t(3.3));
}

TEST_F(TestFp16, AssignInt8AllValues)
{
    // int8_t 的每个取值都能被 fp16 精确表示；非零值的编码唯一，数值相等即保证位模式正确
    for (int i = -128; i <= 127; ++i) {
        const int8_t input = static_cast<int8_t>(i);
        fp16_t value;
        value = input;
        EXPECT_FLOAT_EQ(value.toFloat(), static_cast<float>(i)) << "int8 input: " << i;
    }

    // 数值比较无法区分 +0 和 -0，零的符号位需单独看护
    fp16_t zero;
    zero = static_cast<int8_t>(0);
    EXPECT_EQ(zero.val, 0x0000U);
}

TEST_F(TestFp16, EAGreaterThanEB)
{
    fp16_t v1 = 16.0f;
    fp16_t v2 = 1.0f;
    fp16_t result = v1 / v2;
    fp16_t expected = 16.0f;

    EXPECT_EQ(result.val, expected.val);
}

// ============================================================================
// FP16 to Float8/Float6/Float4 Conversion Tests
// ============================================================================

TEST_F(TestFp16, ConvertToFloat8E4M3)
{
    fp16_t fp16_val(2.5f);
    Float8E4M3FN e4m3(static_cast<float>(fp16_val));
    EXPECT_NEAR(static_cast<float>(e4m3), 2.5f, 0.1f);
}

TEST_F(TestFp16, ConvertToFloat8E5M2)
{
    fp16_t fp16_val(100.0f);
    Float8E5M2 e5m2(static_cast<float>(fp16_val));
    EXPECT_NEAR(static_cast<float>(e5m2), 100.0f, 10.0f);
}

TEST_F(TestFp16, ConvertToFloat8E8M0)
{
    fp16_t fp16_val(4.0f);
    Float8E8M0 e8m0(static_cast<float>(fp16_val));
    EXPECT_FLOAT_EQ(static_cast<float>(e8m0), 4.0f);
}

TEST_F(TestFp16, ConvertToFloat6E3M2)
{
    fp16_t fp16_val(4.0f);
    Float6E3M2 e3m2(static_cast<float>(fp16_val));
    EXPECT_NEAR(static_cast<float>(e3m2), 4.0f, 0.2f);
}

TEST_F(TestFp16, ConvertToFloat6E2M3)
{
    fp16_t fp16_val(3.0f);
    Float6E2M3 e2m3(static_cast<float>(fp16_val));
    EXPECT_NEAR(static_cast<float>(e2m3), 3.0f, 0.2f);
}

TEST_F(TestFp16, ConvertToFloat4E2M1)
{
    fp16_t fp16_val(2.0f);
    Float4E2M1 e2m1(static_cast<float>(fp16_val));
    EXPECT_NEAR(static_cast<float>(e2m1), 2.0f, 0.1f);
}

TEST_F(TestFp16, ConvertToFloat4E1M2)
{
    fp16_t fp16_val(1.5f);
    Float4E1M2 e1m2(static_cast<float>(fp16_val));
    EXPECT_NEAR(static_cast<float>(e1m2), 1.5f, 0.1f);
}

TEST_F(TestFp16, FiniteAdditionOverflow)
{
    for (float sign : {1.0f, -1.0f}) {
        fp16_t a(sign * 40000.0f);
        fp16_t expected(sign * INFINITY);
        EXPECT_EQ((a + a).val, expected.val);
        a += a;
        EXPECT_EQ(a.val, expected.val);
        fp16_t maximum(sign * 65504.0f);
        EXPECT_EQ((maximum + fp16_t(sign * 16.0f)).val, expected.val);
    }
}

TEST_F(TestFp16, FiniteSubtractionOverflow)
{
    for (float sign : {1.0f, -1.0f}) {
        fp16_t a(sign * 40000.0f);
        fp16_t b(-sign * 40000.0f);
        fp16_t expected(sign * INFINITY);
        EXPECT_EQ((a - b).val, expected.val);
        a -= b;
        EXPECT_EQ(a.val, expected.val);
    }
}

TEST_F(TestFp16, FiniteMultiplicationOverflow)
{
    for (float leftSign : {1.0f, -1.0f}) {
        for (float rightSign : {1.0f, -1.0f}) {
            fp16_t a(leftSign * 300.0f);
            fp16_t b(rightSign * 300.0f);
            fp16_t expected(leftSign * rightSign * INFINITY);
            EXPECT_EQ((a * b).val, expected.val);
            a *= b;
            EXPECT_EQ(a.val, expected.val);
            fp16_t maximum(leftSign * 65504.0f);
            EXPECT_EQ((maximum * fp16_t(rightSign * 2.0f)).val, expected.val);
        }
    }
}

TEST_F(TestFp16, FiniteArithmeticOverflowControls)
{
    fp16_t a(200.0f);
    EXPECT_EQ((a * a).val, fp16_t(40000.0f).val);
    fp16_t b(1.5f);
    EXPECT_EQ((b + fp16_t(2.0f)).val, fp16_t(3.5f).val);
    fp16_t maximum(65504.0f);
    EXPECT_EQ((maximum + fp16_t(8.0f)).val, maximum.val);
    EXPECT_EQ((maximum - maximum).val, fp16_t(0.0f).val);
    fp16_t small(0.00006103515625f);
    EXPECT_EQ((small * fp16_t(0.5f)).val, fp16_t(0.000030517578125f).val);
}

TEST_F(TestFp16, NonfiniteArithmeticKeepsNaN)
{
    for (uint16_t bits : {0x7C01U, 0x7E00U, 0x7FFFU, 0xFC01U, 0xFE00U, 0xFFFFU}) {
        fp16_t nan;
        nan.val = bits;
        EXPECT_TRUE(std::isnan(static_cast<float>(nan + fp16_t(1.0f))));
        EXPECT_TRUE(std::isnan(static_cast<float>(nan * fp16_t(1.0f))));
    }
}

TEST_F(TestFp16, BoolSignedZeros)
{
    fp16_t positive(0.0f);
    fp16_t negative(-0.0f);
    EXPECT_EQ(negative.val, 0x8000U);
    EXPECT_EQ(positive, negative);
    EXPECT_FALSE(static_cast<bool>(positive));
    EXPECT_FALSE(static_cast<bool>(negative));
}

TEST_F(TestFp16, BoolConversionMatchesFloatForEveryEncoding)
{
    for (uint32_t bits = 0; bits <= 0xFFFFU; ++bits) {
        fp16_t value;
        value.val = static_cast<uint16_t>(bits);
        EXPECT_EQ(static_cast<bool>(value), static_cast<bool>(static_cast<float>(value))) << "bits=" << bits;
    }
}

// int32_t 赋值的溢出边界：fp16 最大有限值为 65504，超出范围的整数应转换为带符号的无穷。
// INT32_MIN 必须单独看护：它的相反数超出 int32_t 范围，取负路径在 -ftrapv 下会直接中止进程。
TEST_F(TestFp16, AssignInt32OverflowBoundary)
{
    constexpr uint16_t positiveInfinity = 0x7C00U;
    constexpr uint16_t negativeInfinity = 0xFC00U;

    // INT32_MIN：转换过程不得中止，结果为负无穷
    fp16_t int32Min = INT32_MIN;
    EXPECT_EQ(int32Min.val, negativeInfinity);

    // INT32_MIN 的邻近值与 INT32_MAX：同样超出 fp16 范围
    fp16_t int32MinPlusOne = INT32_MIN + 1;
    EXPECT_EQ(int32MinPlusOne.val, negativeInfinity);
    fp16_t int32Max = INT32_MAX;
    EXPECT_EQ(int32Max.val, positiveInfinity);
    fp16_t int32MaxMinusOne = INT32_MAX - 1;
    EXPECT_EQ(int32MaxMinusOne.val, positiveInfinity);

    // 溢出边界两侧：65504 为最大有限值，65520 起向上舍入为无穷
    fp16_t maxFinite = 65504;
    EXPECT_EQ(maxFinite.val, 0x7BFFU);
    fp16_t lastFiniteBeforeOverflow = 65519;
    EXPECT_EQ(lastFiniteBeforeOverflow.val, 0x7BFFU);
    fp16_t firstOverflow = 65520;
    EXPECT_EQ(firstOverflow.val, positiveInfinity);
    fp16_t negativeMaxFinite = -65504;
    EXPECT_EQ(negativeMaxFinite.val, 0xFBFFU);
    fp16_t negativeFirstOverflow = -65520;
    EXPECT_EQ(negativeFirstOverflow.val, negativeInfinity);
}

// 修复不应改变范围内的转换结果：对照值由 fp16 的编码规则推导（符号位 + 偏置指数 + 尾数）
TEST_F(TestFp16, AssignInt32InRangeUnchanged)
{
    fp16_t zero = 0;
    EXPECT_EQ(zero.val, 0x0000U);
    fp16_t one = 1;
    EXPECT_EQ(one.val, 0x3C00U); // 1.0 = 2^0，指数 15
    fp16_t negativeOne = -1;
    EXPECT_EQ(negativeOne.val, 0xBC00U);
    fp16_t eleven = 11;
    EXPECT_EQ(eleven.val, 0x4980U); // 11 = 1.375 * 2^3，指数 18，尾数 0.375 * 1024 = 384
    fp16_t negativeEleven = -11;
    EXPECT_EQ(negativeEleven.val, 0xC980U);
    fp16_t exactPowerOfTwo = 2048;
    EXPECT_EQ(exactPowerOfTwo.val, 0x6800U); // 2048 = 2^11，指数 26
    fp16_t negativePowerOfTwo = -2048;
    EXPECT_EQ(negativePowerOfTwo.val, 0xE800U);
    fp16_t oneUlpAbovePowerOfTwo = 2050; // 2048 至 4095 区间内相邻 fp16 值间隔为 2，2050 可精确表示
    EXPECT_EQ(oneUlpAbovePowerOfTwo.val, 0x6801U);
    fp16_t roundedDownToPowerOfTwo = 2049; // 2049 位于 2048 与 2050 的中点，向偶数舍入到 2048
    EXPECT_EQ(roundedDownToPowerOfTwo.val, 0x6800U);
    fp16_t roundedUpAbovePowerOfTwo = 2051;           // 2051 位于 2050 与 2052 的中点，向偶数舍入到 2052
    EXPECT_EQ(roundedUpAbovePowerOfTwo.val, 0x6802U); // 2052 = 1.00390625 * 2^11
}

// int64_t 赋值的范围判断：等于 INT32_MIN 的值也必须直接返回负无穷，不能回落到 int32_t 赋值
TEST_F(TestFp16, AssignInt64OverflowBoundary)
{
    constexpr uint16_t positiveInfinity = 0x7C00U;
    constexpr uint16_t negativeInfinity = 0xFC00U;

    fp16_t int64Min = static_cast<int64_t>(INT64_MIN);
    EXPECT_EQ(int64Min.val, negativeInfinity);
    fp16_t belowInt32Min = static_cast<int64_t>(INT32_MIN) - 1;
    EXPECT_EQ(belowInt32Min.val, negativeInfinity);
    fp16_t exactlyInt32Min = static_cast<int64_t>(INT32_MIN);
    EXPECT_EQ(exactlyInt32Min.val, negativeInfinity);
    fp16_t int32MinPlusOne = static_cast<int64_t>(INT32_MIN) + 1;
    EXPECT_EQ(int32MinPlusOne.val, negativeInfinity);
    fp16_t exactlyInt32Max = static_cast<int64_t>(INT32_MAX);
    EXPECT_EQ(exactlyInt32Max.val, positiveInfinity);
    fp16_t aboveInt32Max = static_cast<int64_t>(INT32_MAX) + 1;
    EXPECT_EQ(aboveInt32Max.val, positiveInfinity);
    fp16_t int64Max = static_cast<int64_t>(INT64_MAX);
    EXPECT_EQ(int64Max.val, positiveInfinity);

    // int64_t 入口的范围内结果与 int32_t 入口一致
    fp16_t inRange = static_cast<int64_t>(-1024);
    EXPECT_EQ(inRange.val, static_cast<fp16_t>(-1024).val);
    fp16_t inRangePositive = static_cast<int64_t>(1024);
    EXPECT_EQ(inRangePositive.val, static_cast<fp16_t>(1024).val);
}
