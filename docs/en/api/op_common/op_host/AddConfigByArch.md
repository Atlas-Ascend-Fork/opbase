# AddConfigByArch

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:50:04.744Z pushedAt=2026-12-01T08:17:17.715Z nl=2 -->

## Function

Registers the AI Core definitions of operators in batches by NPU architecture (NpuArch). It is a static member function of the `ArchConfigHelper` class under the `opbase` namespace.

One call registers all SoC versions corresponding to the architecture. There is no need to call `AddConfig` for each SoC. The API maintains a mapping table (one-to-many) between architectures and SoC versions internally. The current mapping is as follows:

| NpuArch Constant (Ops::Base Namespace) | Registered SoC Version |
| --- | --- |
| DAV_1001 | ascend910 |
| DAV_2002 | ascend310p |
| DAV_2201 | ascend910b, ascend910_93 |
| DAV_3002 | ascend310b |
| DAV_3003 | kirinx90 |
| DAV_3004 | ascend031 |
| DAV_3102 | ascend610lite |
| DAV_3113 | kirin9030 |
| DAV_3505 | ascend035 |
| DAV_3510 | ascend950, ascend350 |
| DAV_5102 | mc62, ascend630 |
| DAV_5162 | ascend5162 |
| DAV_9201 | ascend960dt |
| DAV_9202 | ascend960pr |

## Prototype

```cpp
static void AddConfigByArch(ops::OpAICoreDef &aicore, NpuArch arch, ops::OpAICoreConfig &aicoreConfig);

static void AddConfigByArch(ops::OpAICoreDef &aicore, NpuArch arch);
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| aicore | Input/Output | AI Core definition of the operator. It is the return value of `this->AICore()` in the OpDef implementation class. |
| arch | Input | NPU architecture. Use the `DAV_*` constants defined under the `Ops::Base` namespace in op_const_def.h. |
| aicoreConfig | Input | AI Core configuration to be registered. If this parameter is not passed, it is equivalent to calling `AddConfig(soc)` for each SoC version in the mapping table. |

## Return Values

None

## Constraints

- If the input `arch` is not in the mapping table, no SoC version is registered and the API returns directly.
- This API is used in the operator registration (OpDef construction) phase. It is not applicable to the Tiling phase.
- In the overload that receives `aicoreConfig`, the same `OpAICoreConfig` object is registered to all SoC versions in the mapping table.

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
#include "op_common/op_host/util/op_arch_helper.h"

class HistogramV2 : public OpDef {
public:
    explicit HistogramV2(const char* name) : OpDef(name)
    {
        // ... Operator input, output, and attribute definitions ...
        OpAICoreConfig aicoreConfig;
        aicoreConfig.DynamicCompileStaticFlag(true).DynamicFormatFlag(true);
        // Register ascend910b and ascend910_93 in one call.
        opbase::ArchConfigHelper::AddConfigByArch(this->AICore(), Ops::Base::DAV_2201, aicoreConfig);
        // Register ascend950 and ascend350 with the default configuration.
        opbase::ArchConfigHelper::AddConfigByArch(this->AICore(), Ops::Base::DAV_3510);
    }
};
```
