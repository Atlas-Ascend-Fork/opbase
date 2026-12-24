/**
 * Copyright (c) 2026 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */

#include "version_gate.h"
#include "acl/acl_rt.h"
#include "opdev/op_log.h"

namespace op {
namespace internal {
#ifndef PRODUCT_SIDE_IS_DEVICE
struct QueryResult {
    aclError ret;
    int32_t version;
};

QueryResult QueryOnce(const Pkg pkg)
{
    // switch 而非数组下标，避免非法/新增枚举值造成越界读；-Wswitch 会在漏配枚举时告警
    const char* pkgName = nullptr;
    switch (pkg) {
        case Pkg::RUNTIME:
            pkgName = "runtime";
            break;
        case Pkg::METADEF:
            pkgName = "metadef";
            break;
        case Pkg::HCOMM:
            pkgName = "hcomm";
            break;
        case Pkg::ASC_DEVKIT:
            pkgName = "asc-devkit";
            break;
        default:
            pkgName = "unknown";
            break;
    }
    int32_t version = -1;
    const aclError ret = aclsysGetVersionNum(const_cast<char*>(pkgName), &version);
    return QueryResult{ret, version};
}

#if defined(NNOPBASE_UT) || defined(NNOPBASE_ST)
struct QueryCache {
    QueryResult result{};
    bool initialized = false;
};

QueryCache gRuntimeQueryCache{};
QueryCache gMetaDefQueryCache{};
QueryCache gHcommQueryCache{};
QueryCache gAscDevkitQueryCache{};
#endif

const QueryResult& GetRuntimeQueryResult()
{
#if defined(NNOPBASE_UT) || defined(NNOPBASE_ST)
    if (!gRuntimeQueryCache.initialized) {
        gRuntimeQueryCache.result = QueryOnce(Pkg::RUNTIME);
        gRuntimeQueryCache.initialized = true;
    }
    return gRuntimeQueryCache.result;
#else
    static const QueryResult result = QueryOnce(Pkg::RUNTIME);
    return result;
#endif
}

const QueryResult& GetMetaDefQueryResult()
{
#if defined(NNOPBASE_UT) || defined(NNOPBASE_ST)
    if (!gMetaDefQueryCache.initialized) {
        gMetaDefQueryCache.result = QueryOnce(Pkg::METADEF);
        gMetaDefQueryCache.initialized = true;
    }
    return gMetaDefQueryCache.result;
#else
    static const QueryResult result = QueryOnce(Pkg::METADEF);
    return result;
#endif
}

const QueryResult& GetHcommQueryResult()
{
#if defined(NNOPBASE_UT) || defined(NNOPBASE_ST)
    if (!gHcommQueryCache.initialized) {
        gHcommQueryCache.result = QueryOnce(Pkg::HCOMM);
        gHcommQueryCache.initialized = true;
    }
    return gHcommQueryCache.result;
#else
    static const QueryResult result = QueryOnce(Pkg::HCOMM);
    return result;
#endif
}

const QueryResult& GetAscDevkitQueryResult()
{
#if defined(NNOPBASE_UT) || defined(NNOPBASE_ST)
    if (!gAscDevkitQueryCache.initialized) {
        gAscDevkitQueryCache.result = QueryOnce(Pkg::ASC_DEVKIT);
        gAscDevkitQueryCache.initialized = true;
    }
    return gAscDevkitQueryCache.result;
#else
    static const QueryResult result = QueryOnce(Pkg::ASC_DEVKIT);
    return result;
#endif
}

#if defined(NNOPBASE_UT) || defined(NNOPBASE_ST)
void ResetVersionQueryCacheForTest()
{
    gRuntimeQueryCache = QueryCache{};
    gMetaDefQueryCache = QueryCache{};
    gHcommQueryCache = QueryCache{};
    gAscDevkitQueryCache = QueryCache{};
}
#endif

FeatureState CheckVersionOnce(const char* featureName, std::initializer_list<VersionGate> requirements)
{
    for (const VersionGate& requirement : requirements) {
        const QueryResult& queryResult = (requirement.pkg == Pkg::RUNTIME)  ? GetRuntimeQueryResult() :
                                         (requirement.pkg == Pkg::METADEF) ? GetMetaDefQueryResult() :
                                         (requirement.pkg == Pkg::ASC_DEVKIT) ? GetAscDevkitQueryResult() :
                                                                             GetHcommQueryResult();
        if (queryResult.ret != ACL_SUCCESS) {
            OP_LOGE(ACLNN_ERR_INNER, "Feature %s is unsupported: query version failed, ret is %d.", featureName,
                    static_cast<int32_t>(queryResult.ret));
            return FeatureState::QUERY_FAILED;
        }

        if (queryResult.version < requirement.minVersion) {
            OP_LOGW("Feature %s is unsupported: real version is %d, required is %d.", featureName, queryResult.version,
                    requirement.minVersion);
            return FeatureState::RUNTIME_UNSUPPORTED;
        }
    }
    return FeatureState::SUPPORTED;
}
#endif

FeatureState CheckVersion(const char* featureName, std::initializer_list<VersionGate> requirements)
{
#ifdef PRODUCT_SIDE_IS_DEVICE
    (void)featureName;
    (void)requirements;
    return FeatureState::DEVICE_BUILD;
#else
    return CheckVersionOnce(featureName, requirements);
#endif
}

} // namespace internal
} // namespace op
