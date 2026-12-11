# AddConfigByArch

## 功能说明

本接口按NPU架构（NpuArch）批量注册算子的AI Core定义，为`opbase`命名空间下`ArchConfigHelper`类的静态成员函数。

一次调用即可完成该架构对应的所有SoC版本的注册，无需逐个SoC调用`AddConfig`。架构与SoC版本的映射关系（一对多）如下：

<!-- npu="910" id1 -->
- DAV_1001：ascend910
<!-- end id1 -->
<!-- npu="310p" id2 -->
- DAV_2002：ascend310p
<!-- end id2 -->
<!-- npu="A3,910b" id3 -->
- DAV_2201：ascend910b、ascend910_93
<!-- end id3 -->
<!-- npu="310b" id4 -->
- DAV_3002：ascend310b
<!-- end id4 -->
<!-- npu="x90" id5 -->
- DAV_3003：kirinx90
<!-- end id5 -->
<!-- npu="9030" id6 -->
- DAV_3113：kirin9030
<!-- end id6 -->
<!-- npu="IPV350" id7 -->
- DAV_3505：ascend035
<!-- end id7 -->
<!-- npu="950" id8 -->
- DAV_3510：ascend950
<!-- end id8 -->
<!-- npu="5162A" id9 -->
- DAV_5162：ascend5162
<!-- end id9 -->
<!-- npu="960" id10 -->
- DAV_9201：ascend960dt
<!-- end id10 -->

## 函数原型

```cpp
static void AddConfigByArch(ops::OpAICoreDef &aicore, NpuArch arch, ops::OpAICoreConfig &aicoreConfig)
```

```cpp
static void AddConfigByArch(ops::OpAICoreDef &aicore, NpuArch arch)
```

## 参数说明

| 参数名 | 输入/输出 | 说明 |
| --- | --- | --- |
| aicore | 输入/输出 | 算子的AI Core定义，取OpDef实现类中`this->AICore()`的返回值。 |
| arch | 输入 | NPU架构，建议使用op_const_def.h中`Ops::Base`命名空间下定义的`DAV_*`常量。 |
| aicoreConfig | 输入 | 待注册的AI Core配置，不传该参数时等价于对映射表内各SoC版本分别调用`AddConfig(soc)`。 |

## 返回值说明

无

## 约束说明

- 入参`arch`不在映射表内时，不注册任何SoC版本，接口直接返回。
- 该接口用于算子注册（OpDef构造）阶段，不适用于Tiling阶段。
- 传入`aicoreConfig`的重载中，同一`OpAICoreConfig`对象会被注册到映射表内的所有SoC版本。

## 调用示例

关键代码示例如下，仅供参考，不支持直接拷贝运行。

```cpp
#include "op_common/op_host/util/op_arch_helper.h"

class HistogramV2 : public OpDef {
public:
    explicit HistogramV2(const char* name) : OpDef(name)
    {
        // ... 算子输入输出与属性定义 ...
        OpAICoreConfig aicoreConfig;
        aicoreConfig.DynamicCompileStaticFlag(true).DynamicFormatFlag(true);
        // 一次调用同时注册ascend910b与ascend910_93
        opbase::ArchConfigHelper::AddConfigByArch(this->AICore(), Ops::Base::DAV_2201, aicoreConfig);
        // 注册ascend950和ascend350，使用默认配置
        opbase::ArchConfigHelper::AddConfigByArch(this->AICore(), Ops::Base::DAV_3510);
    }
};
```
