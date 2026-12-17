# 项目目录

主要目录和文件如下：

```text
├── aicpu_common                                         # AICPU 公共函数实现
├── cmake                                                # 项目构建配置
│   ├── device                                           # 设备侧构建配置
│   ├── config.cmake                                     # 构建选项配置
│   ├── fetch_cann_cmake.cmake                           # 获取 CANN CMake 构建模块
│   ├── legacy_header_deprecation.cmake                  # 旧头文件路径的兼容和弃用配置
│   ├── package.cmake                                    # 打包和安装配置
│   └── variables.cmake                                  # 构建参数配置
├── docs                                                 # 项目文档
│   ├── zh                                               # 中文文档
│   └── en                                               # 英文文档
├── include                                              # 公共头文件
│   ├── aclnnop                                          # aclnn 工具接口头文件
│   ├── nnopbase                                         # nnopbase 模块头文件
│   │   ├── aclnn                                        # aclnn 接口依赖头文件
│   │   └── opdev                                        # 算子开发依赖头文件
│   │       ├── aicpu                                    # AICPU 算子开发头文件
│   │       └── op_common                                # 算子开发通用接口头文件
│   └── op_common                                        # 算子通用接口头文件
│       ├── aicpu_common                                 # AICPU 公共函数头文件
│       ├── log                                          # 日志接口头文件
│       ├── op_graph                                     # 图侧接口头文件
│       ├── op_host                                      # Host 侧接口头文件
│       └── op_kernel                                    # Kernel 侧接口头文件
├── pkg_inc                                              # 包间接口头文件
│   └── op_common                                        # op_common 模块的包间接口头文件
│       └── atvoss                                       # 广播、逐元素计算和归约等接口头文件
├── scripts                                              # 项目脚本
├── src                                                  # 项目源代码
│   ├── aicpu_const_folding                              # AICPU 常量折叠实现
│   ├── nnopbase                                         # nnopbase 源代码
│   │   ├── aicpu                                        # AICPU 框架代码
│   │   ├── common                                       # nnopbase 公共代码
│   │   ├── composite_op                                 # 组合多算子框架代码
│   │   ├── individual_op                                # 单一算子框架代码
│   │   ├── stub                                         # 交叉编译场景打包脚本
│   │   ├── tls_guardian                                 # glibc 兼容性实现
│   │   └── CMakeLists.txt                               # nnopbase 模块构建配置
│   └── op_common                                        # op_common 源代码
│       ├── atvoss                                       # atvoss 接口实现
│       ├── log                                          # 日志接口实现
│       └── op_host                                      # Host 侧接口实现
├── tests                                                # 测试工程
│   ├── CMakeLists.txt                                   # 测试工程构建入口
│   ├── aicpu_const_folding                              # AICPU 常量折叠测试
│   ├── nnopbase                                         # nnopbase 测试
│   │   ├── st                                           # 系统测试
│   │   └── ut                                           # 单元测试
│   └── op_common                                        # op_common 测试
│       └── ut                                           # 单元测试
├── build.sh                                             # 项目构建脚本
├── CMakeLists.txt                                       # 项目 CMake 构建入口
├── CHANGELOG.md                                         # 项目变更日志
├── CHANGELOG_en.md                                      # 英文项目变更日志
├── classify_rule.yaml                                   # 仓库路径分类规则
├── CONTRIBUTING.md                                      # 项目贡献指南
├── CONTRIBUTING_en.md                                   # 英文项目贡献指南
├── install_deps.sh                                      # 项目依赖安装脚本
├── LICENSE                                              # 项目开源许可证
├── OAT.xml                                              # 开源合规检查配置
├── README.md                                            # 项目概览
├── README_en.md                                         # 英文项目概览
├── SECURITY.md                                          # 项目安全声明
├── SECURITY_en.md                                       # 英文项目安全声明
├── Third_Party_Open_Source_Software_List.yaml           # 项目依赖的第三方软件清单
└── version.cmake                                        # 项目版本配置
```
