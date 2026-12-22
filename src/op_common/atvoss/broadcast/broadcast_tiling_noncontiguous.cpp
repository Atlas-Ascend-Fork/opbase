/**
 * Copyright (c) 2025 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */

/*!
 * \file broadcast_tiling_noncontiguous.cpp
 * \brief atvoss broadcast template tiling
 */
#include "op_common/atvoss/broadcast/broadcast_tiling_noncontiguous.h"
#include "op_common/op_host/util/math_util.h"

namespace Ops {
namespace Base {
namespace {
constexpr uint64_t MIN_PER_CORE_ELEMS = 512;
// 行高扩容的固定 cap（950PR 实测阈值）：行数充足（行 tile 数 >= 2×核数）时用 64；
// 行数不足时末轴列数 >= 4096 用 64，否则用 32
constexpr uint64_t LAST_TRANSPOSE_SEG_WIDE_CAP = 64;
constexpr uint64_t LAST_TRANSPOSE_SEG_WIDE_NARROW_CAP = 32;
constexpr uint64_t LAST_TRANSPOSE_SEG_WIDE_WIDE_LAST_AXIS = 4096;
constexpr uint64_t LAST_TRANSPOSE_SEG_WIDE_MIN_ROW_TILES_PER_CORE = 2;
// 行数不足时，加高后少用核的前提：读连续段按 32B 对齐，且基线每核 tile 数不少于该值
constexpr uint64_t LAST_TRANSPOSE_SEG_WIDE_MIN_BASE_TILES_PER_CORE = 6;
// 2B dtype 每核单 tile 反推的最小行高，更小时实测变慢
// 基线行高（2B 为 8 行，4B 为 16 行）下转置输入每次列读只有 16B / 64B，行高扩容旨在加大每次列读的连续数据
constexpr uint64_t LAST_TRANSPOSE_ONE_TILE_MIN_UB_FORMER = 4;
// 303 模板沿行方向切分的最小数据量：行高 × dtype 字节数不少于 128B
constexpr int64_t LAST_TRANSPOSE_MIN_ROW_SPLIT_BYTES = 128;
// 303 模板的基线行高上限 = 128B / 32B × dtype 字节数，即 4 × dtype 字节数（2B 为 8 行，4B 为 16 行）。
// minDtypeBits 来自算子的 dtype 组合，运行时由 BroadcastGetMaxElemNum 保证大于 0；
// 函数内的判断只用于满足静态检查对除数的要求
constexpr int64_t GetLastTransposeBaseUbFormerCap(int64_t minDtypeBits)
{
    const int64_t dtypeBits = minDtypeBits > 0 ? minDtypeBits : BROADCAST_BITS_NUM;
    return LAST_TRANSPOSE_MIN_ROW_SPLIT_BYTES / (BLOCK_LENGTH * BROADCAST_BITS_NUM / dtypeBits);
}
} // namespace

struct LastTransposeSplitResult {
    uint64_t fusedProduct;
    uint64_t dimProductBeforeSplit;
    uint64_t curProduct;
    uint64_t ubFormer;
};

struct ReverseDeriveResult {
    uint64_t maxElemNum;
    uint64_t fusedProduct;
    ubSplitInfo ubInfo;
};

LastTransposeSplitResult GetBlockSplitFactorLastTranspose(const BroadcastTilingData& broadcastTilingData,
                                                          ubSplitInfo& ubInfo, uint64_t maxElemNum,
                                                          const BroadcastComputeParams& computeParams,
                                                          uint64_t ubFormerCapOverride = 0)
{
    int64_t minDtypeBits = computeParams.minDtypeBits;
    int64_t minDtypeBlockAlignSize = BLOCK_LENGTH * BROADCAST_BITS_NUM / minDtypeBits;

    // 做ub切分
    uint64_t curProduct = 1;
    uint64_t ubSplitAxes = 0;
    bool flag = true;
    int32_t shapeLen = broadcastTilingData.dims.back().size();
    int64_t lastAxis = broadcastTilingData.dims.back()[shapeLen - 1];
    int64_t axisBeforelastAxis = broadcastTilingData.dims.back()[shapeLen - 2];

    int64_t ubOuter = 1;
    int64_t ubTail = 1;
    int64_t ubOuterLastAxis = 1;
    int64_t ubTailLastAxis = 1;

    int64_t axisBeforelastAxisSplitFactor = GetLastTransposeBaseUbFormerCap(minDtypeBits);
    int64_t ubFormerCap = axisBeforelastAxisSplitFactor;
    // >0 即生效，覆盖基线 cap；仅在沿末轴切段的分支有效，整段末轴可入 UB 时行高由 maxElemNum 决定。
    // 结果由调用方校验
    if (ubFormerCapOverride > 0) {
        // 行高不超过 tile 元素数，保证末轴段宽 maxElemNum / ubFormer >= 1
        ubFormerCap = std::min(static_cast<int64_t>(ubFormerCapOverride), static_cast<int64_t>(maxElemNum));
    }
    // -2轴切分至少128B, last轴转置至少有两维，所以不用考虑一维场景
    int64_t ubFormer = axisBeforelastAxis > ubFormerCap ? ubFormerCap : axisBeforelastAxis;
    int64_t ubFormerLastAxis = maxElemNum / ubFormer;

    if (lastAxis > ubFormerLastAxis) {
        // 如果-2轴切分完之后，-1轴还能切分则直接切-1轴，-2轴切分直接应用
        ubSplitAxes = shapeLen - 2;
        ubOuterLastAxis = (lastAxis + ubFormerLastAxis - 1) / ubFormerLastAxis;
        ubTailLastAxis = lastAxis - (ubOuterLastAxis - 1) * ubFormerLastAxis;

        ubOuter = (axisBeforelastAxis + ubFormer - 1) / ubFormer;
        ubTail = axisBeforelastAxis - (ubOuter - 1) * ubFormer;
        curProduct = 0;
    } else {
        // 如果 -1轴不够切分，则-2轴往前切分，尽可能多的切分-2轴，甚至到-3轴。
        ubOuterLastAxis = 1;
        ubFormerLastAxis = lastAxis;
        ubTailLastAxis = lastAxis;

        // curProduct需要将补维能力加入，确保后续ub切分的结果是带pad的。
        for (int64_t i = shapeLen - 1; i >= 0; i--) {
            // 遇到倒数第三轴的时候，需要对前两维补pad。
            if (i == shapeLen - 3) {
                curProduct = (curProduct + minDtypeBlockAlignSize - 1) / minDtypeBlockAlignSize *
                             minDtypeBlockAlignSize;
            }
            curProduct *= broadcastTilingData.dims.back()[i];
            if (curProduct > maxElemNum) {
                curProduct = curProduct / broadcastTilingData.dims.back()[i];
                ubSplitAxes = i;
                flag = false;
                break;
            }
        }

        if (flag) {
            curProduct = curProduct / broadcastTilingData.dims.back()[0];
        }

        // ubFormer 不可能在最后一根轴
        ubFormer = maxElemNum / curProduct;
        ubOuter = (broadcastTilingData.dims.back()[ubSplitAxes] + ubFormer - 1) / ubFormer;
        ubTail = broadcastTilingData.dims.back()[ubSplitAxes] - (ubOuter - 1) * ubFormer;
    }

    // 计算ub外轴乘积
    uint64_t dimProductBeforeSplit = 1;
    for (uint64_t i = 0; i < ubSplitAxes; i++) {
        dimProductBeforeSplit *= broadcastTilingData.dims.back()[i];
    }
    uint64_t fusedProduct = ubOuter * dimProductBeforeSplit;

    ubInfo.ubSplitAxis = ubSplitAxes;
    ubInfo.ubFormer = ubFormer;
    ubInfo.ubOuter = ubOuter;
    ubInfo.ubTail = ubTail;
    ubInfo.ubFormerLastAxis = ubFormerLastAxis;
    ubInfo.ubOuterLastAxis = ubOuterLastAxis;
    ubInfo.ubTailLastAxis = ubTailLastAxis;

    return {fusedProduct, dimProductBeforeSplit, curProduct, static_cast<uint64_t>(ubFormer)};
}

ReverseDeriveResult ReverseDeriveLastTransposeMaxElemNum(const BroadcastTilingData& broadcastTilingData,
                                                         uint64_t targetFusedProduct, uint64_t maxUbElems,
                                                         const BroadcastComputeParams& computeParams)
{
    if (targetFusedProduct == 0) {
        return {maxUbElems, 0, ubSplitInfo{}};
    }
    uint64_t totalElems = 1;
    for (uint64_t k = 0; k < broadcastTilingData.dims.back().size(); k++) {
        totalElems *= static_cast<uint64_t>(broadcastTilingData.dims.back()[k]);
    }

    uint64_t initMaxElem = (totalElems + targetFusedProduct - 1) / targetFusedProduct;
    initMaxElem = (initMaxElem + static_cast<uint64_t>(CACHE_LINE) - 1) / static_cast<uint64_t>(CACHE_LINE) *
                  static_cast<uint64_t>(CACHE_LINE);
    if (initMaxElem < MIN_PER_CORE_ELEMS) {
        initMaxElem = MIN_PER_CORE_ELEMS;
    }
    if (initMaxElem > maxUbElems) {
        initMaxElem = maxUbElems;
    }

    ubSplitInfo ubInfo;
    auto split = GetBlockSplitFactorLastTranspose(broadcastTilingData, ubInfo, initMaxElem, computeParams);

    if (split.curProduct == 0) {
        int64_t shapeLen = broadcastTilingData.dims.back().size();
        int64_t lastAxis = broadcastTilingData.dims.back()[shapeLen - 1];

        int64_t minDtypeBits = computeParams.minDtypeBits;
        int64_t splitFactor = GetLastTransposeBaseUbFormerCap(minDtypeBits);
        int64_t ubFormerCap = broadcastTilingData.dims.back()[shapeLen - 2];
        if (ubFormerCap > splitFactor) {
            ubFormerCap = splitFactor;
        }

        uint64_t optHint = initMaxElem / static_cast<uint64_t>(lastAxis) + 1;
        if (optHint > static_cast<uint64_t>(ubFormerCap)) {
            optHint = static_cast<uint64_t>(ubFormerCap);
        }

        ubSplitInfo optUbInfo;
        auto optSplit = GetBlockSplitFactorLastTranspose(broadcastTilingData, optUbInfo, initMaxElem, computeParams,
                                                         optHint);

        return {initMaxElem, optSplit.fusedProduct, optUbInfo};
    }

    if (split.fusedProduct > targetFusedProduct) {
        uint64_t maxUbOuter = targetFusedProduct / split.dimProductBeforeSplit;
        if (maxUbOuter == 0) {
            maxUbOuter = 1;
        }
        uint64_t dimSplit = static_cast<uint64_t>(broadcastTilingData.dims.back()[ubInfo.ubSplitAxis]);
        uint64_t minUbFormer = (dimSplit + maxUbOuter - 1) / maxUbOuter;
        if (minUbFormer < 1) {
            minUbFormer = 1;
        }
        uint64_t optMaxElem = minUbFormer * split.curProduct;
        optMaxElem = (optMaxElem + static_cast<uint64_t>(CACHE_LINE) - 1) / static_cast<uint64_t>(CACHE_LINE) *
                     static_cast<uint64_t>(CACHE_LINE);
        if (optMaxElem < MIN_PER_CORE_ELEMS) {
            optMaxElem = MIN_PER_CORE_ELEMS;
        }
        if (optMaxElem > maxUbElems) {
            optMaxElem = maxUbElems;
        }
        split = GetBlockSplitFactorLastTranspose(broadcastTilingData, ubInfo, optMaxElem, computeParams);
        return {optMaxElem, split.fusedProduct, ubInfo};
    }

    return {initMaxElem, split.fusedProduct, ubInfo};
}

// 行数不足时的段宽扩容。候选行高依次为：每核恰好 1 个 tile 的行高、它向上对齐到 32B 整块的值、固定行高
// （末轴列数 >= LAST_TRANSPOSE_SEG_WIDE_WIDE_LAST_AXIS 时为 LAST_TRANSPOSE_SEG_WIDE_CAP，否则为
// LAST_TRANSPOSE_SEG_WIDE_NARROW_CAP）。取满足采纳条件的候选中用核数最多的，都不满足时返回 fusedProduct=0。
// 采纳条件：加高后最忙核的 tile 数比基线少；用核数减少时，还要求读连续段按 32B 对齐且基线每核 tile 数
// 不少于 LAST_TRANSPOSE_SEG_WIDE_MIN_BASE_TILES_PER_CORE
LastTransposeSplitResult TrySegWideForFewRowsLastTranspose(const BroadcastTilingData& broadcastTilingData,
                                                           ubSplitInfo& ubInfo, uint64_t maxElemNum,
                                                           const BroadcastComputeParams& computeParams,
                                                           uint64_t coreNum, const LastTransposeSplitResult& baseSplit)
{
    const auto& dims = broadcastTilingData.dims.back();
    const uint64_t rowAxis = static_cast<uint64_t>(dims[dims.size() - 2]);
    const uint64_t baseTilesPerCore = Ops::Base::CeilDiv(baseSplit.fusedProduct, coreNum);
    const uint64_t baseCores = Ops::Base::CeilDiv(baseSplit.fusedProduct, baseTilesPerCore);
    const uint64_t alignElems = static_cast<uint64_t>(BLOCK_LENGTH * BROADCAST_BITS_NUM) /
                                static_cast<uint64_t>(computeParams.minDtypeBits);
    const uint64_t rowsPerCore = coreNum / baseSplit.dimProductBeforeSplit;
    const uint64_t oneTileRows = rowsPerCore > 0 ? Ops::Base::CeilDiv(rowAxis, rowsPerCore) : 0;
    const uint64_t fixedRows = dims.back() < static_cast<int64_t>(LAST_TRANSPOSE_SEG_WIDE_WIDE_LAST_AXIS) ?
                                   LAST_TRANSPOSE_SEG_WIDE_NARROW_CAP :
                                   LAST_TRANSPOSE_SEG_WIDE_CAP;
    // 行高下限为基线行高上限，更小时没有收益；上限保证末轴段宽不小于一个 32B 块
    const uint64_t minRows = static_cast<uint64_t>(GetLastTransposeBaseUbFormerCap(computeParams.minDtypeBits));
    const uint64_t maxRows = maxElemNum / alignElems;
    LastTransposeSplitResult bestSplit = baseSplit;
    ubSplitInfo bestUbInfo{};
    uint64_t bestCores = 0;
    for (const uint64_t rows : {oneTileRows, Ops::Base::CeilAlign(oneTileRows, alignElems), fixedRows}) {
        if (rows < minRows || rows > maxRows) {
            continue;
        }
        ubSplitInfo splitUbInfo;
        auto split = GetBlockSplitFactorLastTranspose(broadcastTilingData, splitUbInfo, maxElemNum, computeParams,
                                                      rows);
        const uint64_t tilesPerCore = Ops::Base::CeilDiv(split.fusedProduct, coreNum);
        const uint64_t cores = Ops::Base::CeilDiv(split.fusedProduct, tilesPerCore);
        const bool allowFewerCores = split.ubFormer % alignElems == 0 &&
                                     baseTilesPerCore >= LAST_TRANSPOSE_SEG_WIDE_MIN_BASE_TILES_PER_CORE;
        if (tilesPerCore >= baseTilesPerCore || (cores < baseCores && !allowFewerCores)) {
            continue;
        }
        if (cores > bestCores) {
            bestCores = cores;
            bestSplit = split;
            bestUbInfo = splitUbInfo;
        }
    }
    if (bestCores == 0) {
        return {0, 0, 0, 0};
    }
    ubInfo = bestUbInfo;
    return bestSplit;
}

// 初始 UB 切分：2B/4B dtype 且基线沿末轴切段时做段宽扩容（抬高行高）
// - 行数充足（按固定行高 64 计，行 tile 数 >= 核数×LAST_TRANSPOSE_SEG_WIDE_MIN_ROW_TILES_PER_CORE）：行高取 64；
// - 行数不足：见 TrySegWideForFewRowsLastTranspose。
// 4B dtype 仅在基线欠核（用核数 < 核数）时加高（满核时收益不稳定）
LastTransposeSplitResult GetInitSplitLastTranspose(const BroadcastTilingData& broadcastTilingData, ubSplitInfo& ubInfo,
                                                   uint64_t maxElemNum, const BroadcastComputeParams& computeParams,
                                                   uint64_t coreNum)
{
    auto baseSplit = GetBlockSplitFactorLastTranspose(broadcastTilingData, ubInfo, maxElemNum, computeParams);
    const auto& dims = broadcastTilingData.dims.back();
    const uint64_t rowAxis = static_cast<uint64_t>(dims[dims.size() - 2]);
    const uint64_t baseTilesPerCore = Ops::Base::CeilDiv(baseSplit.fusedProduct, coreNum);
    const uint64_t baseCores = Ops::Base::CeilDiv(baseSplit.fusedProduct, baseTilesPerCore);
    const int64_t dtypeBytes = computeParams.minDtypeBits / BROADCAST_BITS_NUM;
    const bool dtypeSupported = dtypeBytes == DTYPE_BYTES_2 || dtypeBytes == DTYPE_BYTES_4;
    const bool is4Bytes = dtypeBytes == DTYPE_BYTES_4;
    if (!dtypeSupported || baseSplit.curProduct != 0 || (is4Bytes && baseCores >= coreNum)) {
        return baseSplit;
    }
    const uint64_t rowTiles = Ops::Base::CeilDiv(rowAxis, LAST_TRANSPOSE_SEG_WIDE_CAP);
    if (rowTiles < coreNum * LAST_TRANSPOSE_SEG_WIDE_MIN_ROW_TILES_PER_CORE) {
        auto split = TrySegWideForFewRowsLastTranspose(broadcastTilingData, ubInfo, maxElemNum, computeParams, coreNum,
                                                       baseSplit);
        if (split.fusedProduct == 0) {
            OP_LOGD("Broadcast",
                    "Broadcast DoBrodcastTiling. lastTranspose segWide rowsShort rejected: originFusedProduct: %lu "
                    "coreNum: %lu",
                    baseSplit.fusedProduct, coreNum);
            return baseSplit;
        }
        OP_LOGI("Broadcast",
                "Broadcast DoBrodcastTiling. lastTranspose segWide applied: rowsShort originFusedProduct: %lu "
                "newFusedProduct: %lu coreNum: %lu",
                baseSplit.fusedProduct, split.fusedProduct, coreNum);
        return split;
    }
    // 行数充足与行数不足两个分支的行高上限相同：末轴段宽不小于一个 32B 块
    const uint64_t alignElems = static_cast<uint64_t>(BLOCK_LENGTH * BROADCAST_BITS_NUM) /
                                static_cast<uint64_t>(computeParams.minDtypeBits);
    if (LAST_TRANSPOSE_SEG_WIDE_CAP > maxElemNum / alignElems) {
        OP_LOGD("Broadcast", "Broadcast DoBrodcastTiling. lastTranspose segWide rejected: maxElemNum: %lu coreNum: %lu",
                maxElemNum, coreNum);
        return baseSplit;
    }
    auto split = GetBlockSplitFactorLastTranspose(broadcastTilingData, ubInfo, maxElemNum, computeParams,
                                                  LAST_TRANSPOSE_SEG_WIDE_CAP);
    OP_LOGI("Broadcast", "Broadcast DoBrodcastTiling. lastTranspose segWide applied: rowTileNum: %lu coreNum: %lu",
            rowTiles, coreNum);
    return split;
}

// 每核单 tile 反推：取每核恰好 1 个 tile 的行高重建切分（maxElemNum 不变），未生效返回 fusedProduct=0
ReverseDeriveResult TryReverseDeriveLastTransposeOneTilePerCore(const BroadcastTilingData& broadcastTilingData,
                                                                uint64_t maxElemNum,
                                                                const BroadcastComputeParams& computeParams,
                                                                uint64_t coreNum,
                                                                const LastTransposeSplitResult& initSplit)
{
    // 调用方保证基线每核 1 个 tile，此时 dimProductBeforeSplit <= fusedProduct < coreNum，商必 >= 1
    const uint64_t rowsPerCore = coreNum / initSplit.dimProductBeforeSplit;
    const auto& dims = broadcastTilingData.dims.back();
    const uint64_t rowAxis = static_cast<uint64_t>(dims[dims.size() - 2]);
    const uint64_t oneTileRows = Ops::Base::CeilDiv(rowAxis, rowsPerCore);
    ubSplitInfo oneTileUbInfo;
    auto oneTile = GetBlockSplitFactorLastTranspose(broadcastTilingData, oneTileUbInfo, maxElemNum, computeParams,
                                                    oneTileRows);
    const uint64_t alignElems = static_cast<uint64_t>(BLOCK_LENGTH * BROADCAST_BITS_NUM / computeParams.minDtypeBits);
    // 采纳条件：tile 数增加且不超过核数、仍为末轴切段（curProduct == 0），且每次列读的 32B 事务数下降
    // （2B dtype 基线仅 8 行，事务数无法下降，只要求行高不低于 LAST_TRANSPOSE_ONE_TILE_MIN_UB_FORMER）
    const bool tilesIncreased = oneTile.fusedProduct > initSplit.fusedProduct && oneTile.fusedProduct <= coreNum &&
                                oneTile.curProduct == 0;
    const bool columnReadTxnReduced = Ops::Base::CeilDiv(oneTile.ubFormer, alignElems) <
                                      Ops::Base::CeilDiv(initSplit.ubFormer, alignElems);
    const bool twoBytesMinRowsMet = computeParams.minDtypeBits == DTYPE_BYTES_2 * BROADCAST_BITS_NUM &&
                                    oneTile.ubFormer >= LAST_TRANSPOSE_ONE_TILE_MIN_UB_FORMER;
    if (tilesIncreased && (columnReadTxnReduced || twoBytesMinRowsMet)) {
        OP_LOGI("Broadcast",
                "Broadcast DoBrodcastTiling. lastTranspose derive oneTilePerCore applied: originFusedProduct: %lu "
                "newFusedProduct: %lu ubFormer: %ld",
                initSplit.fusedProduct, oneTile.fusedProduct, oneTileUbInfo.ubFormer);
        return {maxElemNum, oneTile.fusedProduct, oneTileUbInfo};
    }
    OP_LOGD("Broadcast",
            "Broadcast DoBrodcastTiling. lastTranspose derive oneTilePerCore rejected: originFusedProduct: %lu "
            "newFusedProduct: %lu originUbFormer: %lu newUbFormer: %lu",
            initSplit.fusedProduct, oneTile.fusedProduct, initSplit.ubFormer, oneTile.ubFormer);
    return {maxElemNum, 0, ubSplitInfo{}};
}

// 填核反推：整段末轴可入 UB 时缩小 maxElemNum，使每核只分切分轴上的 1 行；tile 数增加才采用，
// 未生效返回 fusedProduct=0
ReverseDeriveResult TryFillCoresLastTranspose(const BroadcastTilingData& broadcastTilingData, uint64_t maxElemNum,
                                              const BroadcastComputeParams& computeParams, uint64_t coreNum,
                                              const LastTransposeSplitResult& initSplit, const ubSplitInfo& initUbInfo)
{
    // 调用方保证基线每核 1 个 tile，此时 dimProductBeforeSplit <= fusedProduct < coreNum，商必 >= 1
    const uint64_t rowsPerCore = coreNum / initSplit.dimProductBeforeSplit;
    const uint64_t rowsPerTile = Ops::Base::CeilDiv(
        static_cast<uint64_t>(broadcastTilingData.dims.back()[initUbInfo.ubSplitAxis]), rowsPerCore);
    uint64_t shrunkMaxElemNum = Ops::Base::CeilAlign(rowsPerTile * initSplit.curProduct,
                                                     static_cast<uint64_t>(CACHE_LINE));
    shrunkMaxElemNum = std::max(shrunkMaxElemNum, MIN_PER_CORE_ELEMS);
    ubSplitInfo shrunkUbInfo;
    // 缩小后的 tile 不小于原 tile 时无法增加 tile 数，按未生效处理
    auto shrunkSplit = shrunkMaxElemNum < maxElemNum ?
                           GetBlockSplitFactorLastTranspose(broadcastTilingData, shrunkUbInfo, shrunkMaxElemNum,
                                                            computeParams) :
                           LastTransposeSplitResult{0, 0, 0, 0};
    // 采用条件：tile 数增加（用核数增加）
    if (shrunkSplit.fusedProduct > initSplit.fusedProduct) {
        OP_LOGI("Broadcast",
                "Broadcast DoBrodcastTiling. lastTranspose derive fillCores applied: originFusedProduct: %lu "
                "newFusedProduct: %lu originMaxElemNum: %lu newMaxElemNum: %lu",
                initSplit.fusedProduct, shrunkSplit.fusedProduct, maxElemNum, shrunkMaxElemNum);
        return {shrunkMaxElemNum, shrunkSplit.fusedProduct, shrunkUbInfo};
    }
    OP_LOGD("Broadcast",
            "Broadcast DoBrodcastTiling. lastTranspose derive fillCores rejected: originFusedProduct: %lu "
            "newFusedProduct: %lu newMaxElemNum: %lu",
            initSplit.fusedProduct, shrunkSplit.fusedProduct, shrunkMaxElemNum);
    return {maxElemNum, 0, ubSplitInfo{}};
}

// tile 数少于核数时的反推（调用方保证基线每核 1 个 tile 且欠核），按基线形状二选一：
// 沿末轴切段（curProduct == 0）时压低行高换取更多核；整段末轴可入 UB 时缩小 tile 让每核只分 1 行。
// 未生效返回 fusedProduct=0
ReverseDeriveResult TryReverseDeriveLastTransposeForFewTiles(
    const BroadcastTilingData& broadcastTilingData, uint64_t maxElemNum, const BroadcastComputeParams& computeParams,
    uint64_t coreNum, const LastTransposeSplitResult& initSplit, const ubSplitInfo& initUbInfo)
{
    return initSplit.curProduct == 0 ? TryReverseDeriveLastTransposeOneTilePerCore(broadcastTilingData, maxElemNum,
                                                                                   computeParams, coreNum, initSplit) :
                                       TryFillCoresLastTranspose(broadcastTilingData, maxElemNum, computeParams,
                                                                 coreNum, initSplit, initUbInfo);
}

// 欠核时按场景决定是否反推 maxElemNum，未生效按既有约定返回 fusedProduct=0
ReverseDeriveResult ReverseDeriveLastTransposeForFullCores(const BroadcastTilingData& broadcastTilingData,
                                                           uint64_t maxElemNum,
                                                           const BroadcastComputeParams& computeParams,
                                                           uint64_t coreNum, const LastTransposeSplitResult& initSplit,
                                                           const ubSplitInfo& initUbInfo)
{
    const uint64_t tilesPerCore = Ops::Base::CeilDiv(initSplit.fusedProduct, coreNum);
    const uint64_t cores = Ops::Base::CeilDiv(initSplit.fusedProduct, tilesPerCore);
    // 场景1：基线已用满核，不反推
    if (cores >= coreNum) {
        return {maxElemNum, 0, ubSplitInfo{}};
    }

    // 场景2：自然反推。tile 数增加且最忙核 tile 数不增加才采用
    auto natural = ReverseDeriveLastTransposeMaxElemNum(broadcastTilingData, tilesPerCore * coreNum, maxElemNum,
                                                        computeParams);
    const uint64_t naturalTilesPerCore = Ops::Base::CeilDiv(natural.fusedProduct, coreNum);
    if (natural.fusedProduct > initSplit.fusedProduct && naturalTilesPerCore <= tilesPerCore) {
        OP_LOGI("Broadcast",
                "Broadcast DoBrodcastTiling. reverseDerive applied: originFusedProduct: %lu "
                "newFusedProduct: %lu originMaxElemNum: %lu newMaxElemNum: %lu",
                initSplit.fusedProduct, natural.fusedProduct, maxElemNum, natural.maxElemNum);
        return natural;
    }

    // 场景3：基线每核仅 1 个 tile 且欠核（tile 数少于核数）：见 TryReverseDeriveLastTransposeForFewTiles
    if (tilesPerCore == 1) {
        auto fewTiles = TryReverseDeriveLastTransposeForFewTiles(broadcastTilingData, maxElemNum, computeParams,
                                                                 coreNum, initSplit, initUbInfo);
        if (fewTiles.fusedProduct > 0) {
            return fewTiles;
        }
    }
    // 场景4：以上都不满足，保持基线
    OP_LOGD("Broadcast",
            "Broadcast DoBrodcastTiling. lastTranspose derive skip applied: tilesPerCore: %lu "
            "naturalTilesPerCore: %lu",
            tilesPerCore, naturalTilesPerCore);
    return {maxElemNum, 0, ubSplitInfo{}};
}

ge::graphStatus DoBrodcastTilingLastTranspose(const BroadcastTilingParams& broadcastTilingParams,
                                              BroadcastTilingData& broadcastTilingData)
{
    uint64_t computeKey = BroadcastGetComputeKey();
    auto iter = broadcastTilingParams.computeMap.find(computeKey);
    BroadcastComputeParams computeParams;
    if (iter != broadcastTilingParams.computeMap.end()) {
        computeParams = iter->second;
    } else {
        OP_LOGE("BroadcastTiling", "can not find computeKey: %lu", computeKey);
        return ge::GRAPH_FAILED;
    }
    OP_CHECK_IF(broadcastTilingParams.ubSize < computeParams.extraSize[0],
                OP_LOGE("BroadcastTiling", "ubSize is smaller than extra size."), return ge::GRAPH_FAILED);

    // 获取最大存活空间大小
    uint64_t maxElemNum = BroadcastGetMaxElemNum(broadcastTilingParams.ubSize, computeParams);
    OP_LOGI("Broadcast", "Broadcast DoBrodcastTiling. origin maxElemNum: %lu ubSize: %ld", maxElemNum,
            broadcastTilingParams.ubSize);
    OP_CHECK_IF(broadcastTilingParams.ubSize <= 0, OP_LOGE("BroadcastTiling", "ubSize can not be 0"),
                return ge::GRAPH_FAILED);
    OP_CHECK_IF(broadcastTilingParams.coreNum <= 0, OP_LOGE("BroadcastTiling", "coreNum can not be 0"),
                return ge::GRAPH_FAILED);
    OP_CHECK_IF(maxElemNum == 0, OP_LOGE("BroadcastTiling", "maxElemNum can not be 0"), return ge::GRAPH_FAILED);

    ubSplitInfo ubInfo;
    if (broadcastTilingData.dims.back().size() < 2) {
        OP_LOGE("BroadcastTiling", "The last transpose shape at least 2 dims.");
        return ge::GRAPH_FAILED;
    }
    const uint64_t coreNum = static_cast<uint64_t>(broadcastTilingParams.coreNum);

    auto initSplit = GetInitSplitLastTranspose(broadcastTilingData, ubInfo, maxElemNum, computeParams, coreNum);
    uint64_t fusedProduct = initSplit.fusedProduct;

    auto deriveResult = ReverseDeriveLastTransposeForFullCores(broadcastTilingData, maxElemNum, computeParams, coreNum,
                                                               initSplit, ubInfo);
    if (deriveResult.fusedProduct > fusedProduct) {
        maxElemNum = deriveResult.maxElemNum;
        fusedProduct = deriveResult.fusedProduct;
        ubInfo = deriveResult.ubInfo;
    }

    uint64_t blockFormer = Ops::Base::CeilDiv(fusedProduct, coreNum);
    uint64_t blockNum = Ops::Base::CeilDiv(fusedProduct, blockFormer);
    uint64_t blockTail = fusedProduct - (blockNum - 1) * blockFormer;
    uint64_t dimProductBeforeUbInner = fusedProduct;
    OP_LOGI("Broadcast",
            "Broadcast DoBrodcastTiling. maxElemNum: %lu fusedProduct: %lu ubFormer: %ld "
            "blockFormer: %lu blockNum: %lu",
            maxElemNum, fusedProduct, ubInfo.ubFormer, blockFormer, blockNum);

    broadcastTilingData.ubSplitAxis = ubInfo.ubSplitAxis;
    broadcastTilingData.ubFormer = ubInfo.ubFormer;
    broadcastTilingData.ubOuter = ubInfo.ubOuter;
    broadcastTilingData.ubTail = ubInfo.ubTail;
    broadcastTilingData.ubFormerLastAxis = ubInfo.ubFormerLastAxis;
    broadcastTilingData.ubOuterLastAxis = ubInfo.ubOuterLastAxis;
    broadcastTilingData.ubTailLastAxis = ubInfo.ubTailLastAxis;

    broadcastTilingData.blockFormer = blockFormer;
    broadcastTilingData.blockNum = blockNum;
    broadcastTilingData.blockTail = blockTail;
    broadcastTilingData.dimProductBeforeUbInner = dimProductBeforeUbInner;
    broadcastTilingData.elemNum = maxElemNum;

    int64_t minDtypeBits = computeParams.minDtypeBits;
    int64_t minDtypeBlockAlignSize = BLOCK_LENGTH * BROADCAST_BITS_NUM / minDtypeBits;
    broadcastTilingData.minDtypeBlockAlignSize = minDtypeBlockAlignSize;

    uint64_t scheduleKey = BroadcastGetScheduleKey(broadcastTilingData.shapeLen - broadcastTilingData.ubSplitAxis);
    broadcastTilingData.innerKey = computeKey * BROADCAST_COMPUTE_KEY_OFFSET + scheduleKey;
    return ge::GRAPH_SUCCESS;
}

struct NLastSplitResult {
    uint64_t fusedProduct;
    uint64_t dimProductBeforeSplit;
    uint64_t curProduct;
};

NLastSplitResult GetBlockSplitFactorNLastTranspose(const BroadcastTilingData& broadcastTilingData, ubSplitInfo& ubInfo,
                                                   uint64_t maxElemNum, const BroadcastComputeParams& computeParams,
                                                   bool isUbBroadcast)
{
    int64_t minDtypeBits = computeParams.minDtypeBits;
    int64_t minDtypeBlockAlignSize = BLOCK_LENGTH * BROADCAST_BITS_NUM / minDtypeBits;

    // 做ub切分
    uint64_t curProduct = 1;
    uint64_t ubSplitAxes = 0;
    bool flag = true;

    int64_t boundaryNum = 2;
    if (isUbBroadcast) {
        boundaryNum = 1;
    }

    for (int64_t i = broadcastTilingData.dims.back().size() - 1; i >= 0; i--) {
        curProduct *= broadcastTilingData.dims.back()[i];
        if (i == static_cast<int64_t>(broadcastTilingData.dims.back().size() - boundaryNum)) {
            curProduct = ((curProduct + minDtypeBlockAlignSize - 1) / minDtypeBlockAlignSize) * minDtypeBlockAlignSize;
        }
        if (curProduct > maxElemNum) {
            curProduct = curProduct / broadcastTilingData.dims.back()[i];
            ubSplitAxes = i;
            flag = false;
            break;
        }
    }

    // 全部能放下，则去掉第一个维度
    if (flag) {
        curProduct = curProduct / broadcastTilingData.dims.back()[0];
    }

    uint32_t ubFormer = 0; // 表示当前切分轴的切分因子
    if (broadcastTilingData.dims.back().size() == 1) {
        ubFormer = maxElemNum;
    } else {
        ubFormer = maxElemNum / curProduct;
    }

    uint64_t ubOuter = (broadcastTilingData.dims.back()[ubSplitAxes] + ubFormer - 1) / ubFormer;
    uint64_t ubTail = broadcastTilingData.dims.back()[ubSplitAxes] - (ubOuter - 1) * ubFormer;

    // 计算ub外轴乘积
    uint64_t dimProductBeforeSplit = 1;
    for (uint64_t i = 0; i < ubSplitAxes; i++) {
        dimProductBeforeSplit *= broadcastTilingData.dims.back()[i];
    }
    uint64_t fusedProduct = ubOuter * dimProductBeforeSplit;

    ubInfo.ubFormer = ubFormer;
    ubInfo.ubSplitAxis = ubSplitAxes;
    ubInfo.ubOuter = ubOuter;
    ubInfo.ubTail = ubTail;

    return {fusedProduct, dimProductBeforeSplit, curProduct};
}

ReverseDeriveResult ReverseDeriveNLastTransposeMaxElemNum(const BroadcastTilingData& broadcastTilingData,
                                                          uint64_t targetFusedProduct, uint64_t maxUbElems,
                                                          const BroadcastComputeParams& computeParams,
                                                          bool isUbBroadcast)
{
    if (targetFusedProduct == 0) {
        return {maxUbElems, 0, ubSplitInfo{}};
    }
    uint64_t totalElems = 1;
    for (uint64_t k = 0; k < broadcastTilingData.dims.back().size(); k++) {
        totalElems *= static_cast<uint64_t>(broadcastTilingData.dims.back()[k]);
    }

    uint64_t initMaxElem = (totalElems + targetFusedProduct - 1) / targetFusedProduct;
    initMaxElem = (initMaxElem + static_cast<uint64_t>(CACHE_LINE) - 1) / static_cast<uint64_t>(CACHE_LINE) *
                  static_cast<uint64_t>(CACHE_LINE);
    if (initMaxElem < MIN_PER_CORE_ELEMS) {
        initMaxElem = MIN_PER_CORE_ELEMS;
    }
    if (initMaxElem > maxUbElems) {
        initMaxElem = maxUbElems;
    }

    ubSplitInfo ubInfo;
    auto split = GetBlockSplitFactorNLastTranspose(broadcastTilingData, ubInfo, initMaxElem, computeParams,
                                                   isUbBroadcast);

    if (split.fusedProduct > targetFusedProduct) {
        uint64_t maxUbOuter = targetFusedProduct / split.dimProductBeforeSplit;
        if (maxUbOuter == 0) {
            maxUbOuter = 1;
        }
        uint64_t dimSplit = static_cast<uint64_t>(broadcastTilingData.dims.back()[ubInfo.ubSplitAxis]);
        uint64_t minUbFormer = (dimSplit + maxUbOuter - 1) / maxUbOuter;
        if (minUbFormer < 1) {
            minUbFormer = 1;
        }
        uint64_t optMaxElem = minUbFormer * split.curProduct;
        optMaxElem = (optMaxElem + static_cast<uint64_t>(CACHE_LINE) - 1) / static_cast<uint64_t>(CACHE_LINE) *
                     static_cast<uint64_t>(CACHE_LINE);
        if (optMaxElem < MIN_PER_CORE_ELEMS) {
            optMaxElem = MIN_PER_CORE_ELEMS;
        }
        if (optMaxElem > maxUbElems) {
            optMaxElem = maxUbElems;
        }
        split = GetBlockSplitFactorNLastTranspose(broadcastTilingData, ubInfo, optMaxElem, computeParams,
                                                  isUbBroadcast);
        return {optMaxElem, split.fusedProduct, ubInfo};
    }

    return {initMaxElem, split.fusedProduct, ubInfo};
}

ge::graphStatus DoBrodcastTilingNLastTranspose(const BroadcastTilingParams& broadcastTilingParams,
                                               BroadcastTilingData& broadcastTilingData, bool isUbBroadcast)
{
    uint64_t computeKey = BroadcastGetComputeKey();
    auto iter = broadcastTilingParams.computeMap.find(computeKey);
    BroadcastComputeParams computeParams;
    if (iter != broadcastTilingParams.computeMap.end()) {
        computeParams = iter->second;
    } else {
        OP_LOGE("BroadcastTiling", "can not find computeKey: %lu", computeKey);
        return ge::GRAPH_FAILED;
    }
    OP_CHECK_IF(broadcastTilingParams.ubSize < computeParams.extraSize[0],
                OP_LOGE("BroadcastTiling", "ubSize is smaller than extra size."), return ge::GRAPH_FAILED);

    // 获取最大存活空间大小
    uint64_t maxElemNum = BroadcastGetMaxElemNum(broadcastTilingParams.ubSize, computeParams);
    OP_LOGI("Broadcast", "Broadcast DoBrodcastTiling. origin maxElemNum: %lu ubSize: %ld", maxElemNum,
            broadcastTilingParams.ubSize);
    OP_CHECK_IF(broadcastTilingParams.ubSize <= 0, OP_LOGE("BroadcastTiling", "ubSize can not be 0"),
                return ge::GRAPH_FAILED);
    OP_CHECK_IF(broadcastTilingParams.coreNum <= 0, OP_LOGE("BroadcastTiling", "coreNum can not be 0"),
                return ge::GRAPH_FAILED);
    OP_CHECK_IF(maxElemNum == 0, OP_LOGE("BroadcastTiling", "maxElemNum can not be 0"), return ge::GRAPH_FAILED);

    ubSplitInfo ubInfo;
    auto split = GetBlockSplitFactorNLastTranspose(broadcastTilingData, ubInfo, maxElemNum, computeParams,
                                                   isUbBroadcast);
    uint64_t fusedProduct = split.fusedProduct;
    uint64_t blockFormer = (fusedProduct + broadcastTilingParams.coreNum - 1) / broadcastTilingParams.coreNum;
    uint64_t blockNum = (fusedProduct + blockFormer - 1) / blockFormer;

    // 非连续场景默认多核优先：当核数未用满时，反推maxElemNum使blockNum尽可能接近coreNum
    if (blockNum < static_cast<uint64_t>(broadcastTilingParams.coreNum)) {
        uint64_t coreNum = static_cast<uint64_t>(broadcastTilingParams.coreNum);
        uint64_t originFusedProduct = fusedProduct;
        uint64_t originMaxElemNum = maxElemNum;

        uint64_t blockFormerLowerBound = (fusedProduct + coreNum - 1) / coreNum;
        uint64_t target = blockFormerLowerBound * coreNum;
        OP_LOGI("Broadcast",
                "Broadcast DoBrodcastTiling. reverseDerive: originFusedProduct: %lu target: %lu "
                "blockFormerLowerBound: %lu",
                fusedProduct, target, blockFormerLowerBound);

        auto result = ReverseDeriveNLastTransposeMaxElemNum(broadcastTilingData, target, originMaxElemNum,
                                                            computeParams, isUbBroadcast);
        if (result.fusedProduct > originFusedProduct) {
            OP_LOGI("Broadcast",
                    "Broadcast DoBrodcastTiling. reverseDerive applied: originFusedProduct: %lu "
                    "newFusedProduct: %lu originMaxElemNum: %lu newMaxElemNum: %lu",
                    originFusedProduct, result.fusedProduct, originMaxElemNum, result.maxElemNum);
            maxElemNum = result.maxElemNum;
            fusedProduct = result.fusedProduct;
            ubInfo = result.ubInfo;
            blockFormer = (fusedProduct + coreNum - 1) / coreNum;
            blockNum = (fusedProduct + blockFormer - 1) / blockFormer;
        }
    }

    uint64_t blockTail = fusedProduct - (blockNum - 1) * blockFormer;
    uint64_t dimProductBeforeUbInner = fusedProduct;
    OP_LOGI("Broadcast",
            "Broadcast DoBrodcastTiling. maxElemNum: %lu fusedProduct: %lu ubFormer: %ld "
            "blockFormer: %lu blockNum: %lu",
            maxElemNum, fusedProduct, ubInfo.ubFormer, blockFormer, blockNum);

    broadcastTilingData.ubSplitAxis = ubInfo.ubSplitAxis;
    broadcastTilingData.ubFormer = ubInfo.ubFormer;
    broadcastTilingData.ubOuter = ubInfo.ubOuter;
    broadcastTilingData.ubTail = ubInfo.ubTail;

    broadcastTilingData.blockFormer = blockFormer;
    broadcastTilingData.blockNum = blockNum;
    broadcastTilingData.blockTail = blockTail;
    broadcastTilingData.dimProductBeforeUbInner = dimProductBeforeUbInner;
    broadcastTilingData.elemNum = maxElemNum;
    int64_t minDtypeBits = computeParams.minDtypeBits;
    int64_t minDtypeBlockAlignSize = BLOCK_LENGTH * BROADCAST_BITS_NUM / minDtypeBits;
    broadcastTilingData.minDtypeBlockAlignSize = minDtypeBlockAlignSize;
    uint64_t scheduleKey = BroadcastGetScheduleKey(broadcastTilingData.shapeLen - broadcastTilingData.ubSplitAxis);
    broadcastTilingData.innerKey = computeKey * BROADCAST_COMPUTE_KEY_OFFSET + scheduleKey;
    return ge::GRAPH_SUCCESS;
}

NLastSplitResult GetBlockSplitFactorNonContiguousBase(const BroadcastTilingData& broadcastTilingData,
                                                      ubSplitInfo& ubInfo, uint64_t maxElemNum)
{
    uint64_t curProduct = 1;
    uint64_t ubSplitAxes = 0;
    bool flag = true;
    for (int64_t i = broadcastTilingData.dims.back().size() - 1; i >= 0; i--) {
        curProduct *= broadcastTilingData.dims.back()[i];
        if (curProduct > maxElemNum) {
            curProduct = curProduct / broadcastTilingData.dims.back()[i];
            ubSplitAxes = i;
            flag = false;
            break;
        }
    }
    if (flag) {
        curProduct = curProduct / broadcastTilingData.dims.back()[0];
    }

    uint32_t ubFormer = 0;
    if (broadcastTilingData.dims.back().size() == 1) {
        ubFormer = maxElemNum;
    } else {
        ubFormer = maxElemNum / curProduct;
    }

    uint64_t ubOuter = (broadcastTilingData.dims.back()[ubSplitAxes] + ubFormer - 1) / ubFormer;
    uint64_t ubTail = broadcastTilingData.dims.back()[ubSplitAxes] - (ubOuter - 1) * ubFormer;

    uint64_t dimProductBeforeSplit = 1;
    for (uint64_t i = 0; i < ubSplitAxes; i++) {
        dimProductBeforeSplit *= broadcastTilingData.dims.back()[i];
    }
    uint64_t fusedProduct = ubOuter * dimProductBeforeSplit;

    ubInfo.ubFormer = ubFormer;
    ubInfo.ubSplitAxis = ubSplitAxes;
    ubInfo.ubOuter = ubOuter;
    ubInfo.ubTail = ubTail;

    return {fusedProduct, dimProductBeforeSplit, curProduct};
}

ReverseDeriveResult ReverseDeriveNonContiguousBaseMaxElemNum(const BroadcastTilingData& broadcastTilingData,
                                                             uint64_t targetFusedProduct, uint64_t maxUbElems)
{
    if (targetFusedProduct == 0) {
        return {maxUbElems, 0, ubSplitInfo{}};
    }
    uint64_t totalElems = 1;
    for (uint64_t k = 0; k < broadcastTilingData.dims.back().size(); k++) {
        totalElems *= static_cast<uint64_t>(broadcastTilingData.dims.back()[k]);
    }

    uint64_t initMaxElem = (totalElems + targetFusedProduct - 1) / targetFusedProduct;
    initMaxElem = (initMaxElem + static_cast<uint64_t>(CACHE_LINE) - 1) / static_cast<uint64_t>(CACHE_LINE) *
                  static_cast<uint64_t>(CACHE_LINE);
    if (initMaxElem < MIN_PER_CORE_ELEMS) {
        initMaxElem = MIN_PER_CORE_ELEMS;
    }
    if (initMaxElem > maxUbElems) {
        initMaxElem = maxUbElems;
    }

    ubSplitInfo ubInfo;
    auto split = GetBlockSplitFactorNonContiguousBase(broadcastTilingData, ubInfo, initMaxElem);

    if (split.fusedProduct > targetFusedProduct) {
        uint64_t maxUbOuter = targetFusedProduct / split.dimProductBeforeSplit;
        if (maxUbOuter == 0) {
            maxUbOuter = 1;
        }
        uint64_t dimSplit = static_cast<uint64_t>(broadcastTilingData.dims.back()[ubInfo.ubSplitAxis]);
        uint64_t minUbFormer = (dimSplit + maxUbOuter - 1) / maxUbOuter;
        if (minUbFormer < 1) {
            minUbFormer = 1;
        }
        uint64_t optMaxElem = minUbFormer * split.curProduct;
        optMaxElem = (optMaxElem + static_cast<uint64_t>(CACHE_LINE) - 1) / static_cast<uint64_t>(CACHE_LINE) *
                     static_cast<uint64_t>(CACHE_LINE);
        if (optMaxElem < MIN_PER_CORE_ELEMS) {
            optMaxElem = MIN_PER_CORE_ELEMS;
        }
        if (optMaxElem > maxUbElems) {
            optMaxElem = maxUbElems;
        }
        split = GetBlockSplitFactorNonContiguousBase(broadcastTilingData, ubInfo, optMaxElem);
        return {optMaxElem, split.fusedProduct, ubInfo};
    }

    return {initMaxElem, split.fusedProduct, ubInfo};
}

ge::graphStatus DoBrodcastTilingNonContiguousBase(const BroadcastTilingParams& broadcastTilingParams,
                                                  BroadcastTilingData& broadcastTilingData)
{
    uint64_t computeKey = BroadcastGetComputeKey();
    auto iter = broadcastTilingParams.computeMap.find(computeKey);
    BroadcastComputeParams computeParams;
    if (iter != broadcastTilingParams.computeMap.end()) {
        computeParams = iter->second;
    } else {
        OP_LOGE("BroadcastTiling", "can not find computeKey");
        return ge::GRAPH_FAILED;
    }
    OP_CHECK_IF(broadcastTilingParams.ubSize < computeParams.extraSize[0],
                OP_LOGE("BroadcastTiling", "ubSize is smaller than extra size."), return ge::GRAPH_FAILED);

    uint64_t maxElemNum = BroadcastGetMaxElemNum(broadcastTilingParams.ubSize, computeParams);
    OP_LOGI("Broadcast", "Broadcast DoBrodcastTiling. origin maxElemNum: %lu ubSize: %ld", maxElemNum,
            broadcastTilingParams.ubSize);
    OP_CHECK_IF(broadcastTilingParams.ubSize <= 0, OP_LOGE("BroadcastTiling", "ubSize can not be 0"),
                return ge::GRAPH_FAILED);
    OP_CHECK_IF(broadcastTilingParams.coreNum <= 0, OP_LOGE("BroadcastTiling", "coreNum can not be 0"),
                return ge::GRAPH_FAILED);
    OP_CHECK_IF(maxElemNum == 0, OP_LOGE("BroadcastTiling", "maxElemNum can not be 0"), return ge::GRAPH_FAILED);

    ubSplitInfo ubInfo;
    auto split = GetBlockSplitFactorNonContiguousBase(broadcastTilingData, ubInfo, maxElemNum);
    uint64_t fusedProduct = split.fusedProduct;
    uint64_t blockFormer = (fusedProduct + broadcastTilingParams.coreNum - 1) / broadcastTilingParams.coreNum;
    uint64_t blockNum = (fusedProduct + blockFormer - 1) / blockFormer;

    // 非连续场景默认多核优先：当核数未用满时，反推maxElemNum使blockNum尽可能接近coreNum
    if (blockNum < static_cast<uint64_t>(broadcastTilingParams.coreNum)) {
        uint64_t coreNum = static_cast<uint64_t>(broadcastTilingParams.coreNum);
        uint64_t originFusedProduct = fusedProduct;
        uint64_t originMaxElemNum = maxElemNum;

        uint64_t blockFormerLowerBound = (fusedProduct + coreNum - 1) / coreNum;
        uint64_t target = blockFormerLowerBound * coreNum;
        OP_LOGI("Broadcast",
                "Broadcast DoBrodcastTiling. reverseDerive: originFusedProduct: %lu target: %lu "
                "blockFormerLowerBound: %lu",
                fusedProduct, target, blockFormerLowerBound);

        auto result = ReverseDeriveNonContiguousBaseMaxElemNum(broadcastTilingData, target, originMaxElemNum);
        if (result.fusedProduct > originFusedProduct) {
            OP_LOGI("Broadcast",
                    "Broadcast DoBrodcastTiling. reverseDerive applied: originFusedProduct: %lu "
                    "newFusedProduct: %lu originMaxElemNum: %lu newMaxElemNum: %lu",
                    originFusedProduct, result.fusedProduct, originMaxElemNum, result.maxElemNum);
            maxElemNum = result.maxElemNum;
            fusedProduct = result.fusedProduct;
            ubInfo = result.ubInfo;
            blockFormer = (fusedProduct + coreNum - 1) / coreNum;
            blockNum = (fusedProduct + blockFormer - 1) / blockFormer;
        }
    }

    uint64_t blockTail = fusedProduct - (blockNum - 1) * blockFormer;
    uint64_t dimProductBeforeUbInner = fusedProduct;
    OP_LOGI("Broadcast",
            "Broadcast DoBrodcastTiling. maxElemNum: %lu fusedProduct: %lu ubFormer: %ld "
            "blockFormer: %lu blockNum: %lu",
            maxElemNum, fusedProduct, ubInfo.ubFormer, blockFormer, blockNum);

    broadcastTilingData.ubSplitAxis = ubInfo.ubSplitAxis;
    broadcastTilingData.ubFormer = ubInfo.ubFormer;
    broadcastTilingData.ubOuter = ubInfo.ubOuter;
    broadcastTilingData.ubTail = ubInfo.ubTail;

    broadcastTilingData.blockFormer = blockFormer;
    broadcastTilingData.blockNum = blockNum;
    broadcastTilingData.blockTail = blockTail;
    broadcastTilingData.dimProductBeforeUbInner = dimProductBeforeUbInner;
    broadcastTilingData.elemNum = maxElemNum;

    uint64_t scheduleKey = BroadcastGetScheduleKey(broadcastTilingData.shapeLen - broadcastTilingData.ubSplitAxis);
    broadcastTilingData.innerKey = computeKey * BROADCAST_COMPUTE_KEY_OFFSET + scheduleKey;
    return ge::GRAPH_SUCCESS;
}

} // namespace Base
} // namespace Ops
