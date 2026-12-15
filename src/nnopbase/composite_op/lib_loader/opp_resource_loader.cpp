/**
 * Copyright (c) 2025 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */

#include "opp_resource_loader.h"

#include <mutex>
#include <dlfcn.h>

#include "base/registry/opp_package_utils.h"
#include "graph/ge_error_codes.h"
#include "mmpa/mmpa_api.h"

#include "op_proto_loader.h"
#include "op_tiling_loader.h"
#include "opdev/op_log.h"
#include "file_utils.h"

using namespace std;
namespace op {
namespace opploader {

void LoadAllOppPackage()
{
    static std::once_flag loadFlag;
    std::call_once(loadFlag, [&]() {
        OP_LOGI("Start to load all OPP package.");
        OP_CHECK_NO_RETURN(gert::OppPackageUtils::LoadAllOppPackage() == ge::GRAPH_SUCCESS,
                           OP_LOGW("LoadAllOppPackage failed."));
        OP_LOGI("Load OPP package completed.");
    });
}
} // namespace opploader
} // namespace op
