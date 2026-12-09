# Project Directory

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:52:20.667Z pushedAt=2026-12-01T08:17:17.758Z nl=2 -->

The detailed directory hierarchy is described as follows:

```text
├── aicpu_common                                        # AICPU common function implementation
├── cmake                                               # Project build directory
│   ├── third_party                                     # Build configuration directory for third-party dependencies
│   ├── aarch64-hcc-toolchain.cmake                     # Project build toolchain configuration file
│   ├── config.cmake                                    # Project build option configuration file    
│   ├── makeself.cmake                                  # Custom makeself packaging file for the project
│   ├── package.cmake                                   # Project build, packaging, and installation configuration file
│   ├── Third_Party_Open_Source_Software_List.yaml      # List of third-party software libraries the project depends on
│   └── variables.cmake                                 # Project build parameter configuration file
├── docs                                                # Project documentation directory (zh for Chinese, en for English)
├── include                                             # Project public header files
│   └── nnopbase                                        # nnopbase module header files
│        ├── aclnn                                      # Header files that aclnn APIs depend on
│        └── opdev                                      # Header files that operator development depends on
│            ├── aicpu                                  # Header files for AICPU operator development
│            └── op_common                              # Common operator API header files
├── pkg_inc                                             # Inter-package API header file directory
│   └── op_common                                       # op_common module header files
│       ├── atvoss                                      # atvoss API header files, including broadcast, elewise, etc.
│       ├── log                                         # Log-related API header files
│       ├── op_host                                     # Host-side API header files
│       ├── aicpu_common                                # AICPU common function header files
│       └── op_kernel                                   # Kernel-side API header files
├── scripts                                             # Project script file directory
├── src
|   └── nnopbase                                        # nnopbase source code directory
│       ├── aicpu                                       # AICPU framework code
│       ├── common                                      # nnopbase common files
│       ├── composite_op                                # Composite multi-operator framework code
│       ├── individual_op                               # Single-operator framework code
│       ├── stub                                        # Packaging scripts for cross-compilation scenarios
│       ├── tls_guardian                                # Patch for resolving glibc issues
│       └── CMakeLists.txt                              # nnopbase module build configuration file
│   └── op_common                                       # op_common source code implementation
│       ├── atvoss                                      # atvoss API source code implementation
│       ├── log                                         # Log-related API source code implementation
│       └── op_host                                     # Host-side API source code implementation
├── tests                                               # Test project directory
│   ├── CMakeLists.txt
│   └── ut                                              # UT case project
│       ├── CMakeLists.txt                              # cmakelist script for the UT project
│       └── op_common                                   # op_common test project
├── build.sh                                            # Project build script
├── CMakeLists.txt                                      # Project cmakelist entry
├── CONTRIBUTING.md                                     # Project contribution guide file
├── install_deps.sh                                     # Project dependency installation script
├── LICENSE                                             # Project open source license information
├── OAT.xml                                             # Configuration script used by repository tools to check license compliance
├── README.md                                           # Project overview document
├── SECURITY.md                                         # Project security statement file
└── version.info                                        # Project version information
```
