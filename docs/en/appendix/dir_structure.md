# Project Directory

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:52:20.667Z pushedAt=2026-12-01T08:17:17.758Z nl=2 -->

The main directories and files are listed below.

```text
├── aicpu_common                                         # AICPU common function implementations
├── cmake                                                # Project build configuration
│   ├── device                                           # Device build configuration
│   ├── config.cmake                                     # Build option configuration
│   ├── fetch_cann_cmake.cmake                           # Fetches the CANN CMake modules
│   ├── legacy_header_deprecation.cmake                  # Compatibility and deprecation settings for legacy header paths
│   ├── package.cmake                                    # Packaging and installation configuration
│   └── variables.cmake                                  # Build parameter configuration
├── docs                                                 # Project documentation
│   ├── zh                                               # Chinese documentation
│   └── en                                               # English documentation
├── include                                              # Public headers
│   ├── aclnnop                                          # Headers for aclnn utility APIs
│   ├── nnopbase                                         # nnopbase module headers
│   │   ├── aclnn                                        # Headers required by aclnn APIs
│   │   └── opdev                                        # Headers for operator development
│   │       ├── aicpu                                    # Headers for AICPU operator development
│   │       └── op_common                                # Common API headers for operator development
│   └── op_common                                        # Common operator API headers
│       ├── aicpu_common                                 # Headers for AICPU common functions
│       ├── log                                          # Logging API headers
│       ├── op_graph                                     # Graph-side API headers
│       ├── op_host                                      # Host-side API headers
│       └── op_kernel                                    # Kernel-side API headers
├── pkg_inc                                              # Inter-package API headers
│   └── op_common                                        # Inter-package API headers for op_common
│       └── atvoss                                       # Headers for broadcast, elementwise, and reduction APIs
├── scripts                                              # Project scripts
├── src                                                  # Project source code
│   ├── aicpu_const_folding                              # AICPU constant folding implementation
│   ├── nnopbase                                         # nnopbase source code
│   │   ├── aicpu                                        # AICPU framework code
│   │   ├── common                                       # Shared nnopbase code
│   │   ├── composite_op                                 # Composite operator framework code
│   │   ├── individual_op                                # Single-operator framework code
│   │   ├── stub                                         # Packaging scripts for cross-compilation
│   │   ├── tls_guardian                                 # glibc compatibility code
│   │   └── CMakeLists.txt                               # nnopbase module build configuration
│   └── op_common                                        # op_common source code
│       ├── atvoss                                       # atvoss API implementation
│       ├── log                                          # Logging API implementation
│       └── op_host                                      # Host-side API implementation
├── tests                                                # Test projects
│   ├── CMakeLists.txt                                   # Test build entry point
│   ├── aicpu_const_folding                              # AICPU constant folding tests
│   ├── nnopbase                                         # nnopbase tests
│   │   ├── st                                           # System tests
│   │   └── ut                                           # Unit tests
│   └── op_common                                        # op_common tests
│       └── ut                                           # Unit tests
├── build.sh                                             # Project build script
├── CMakeLists.txt                                       # Project CMake build entry point
├── CHANGELOG.md                                         # Project changelog
├── CHANGELOG_en.md                                      # English project changelog
├── classify_rule.yaml                                   # Repository path classification rules
├── CONTRIBUTING.md                                      # Project contribution guide
├── CONTRIBUTING_en.md                                   # English contribution guide
├── install_deps.sh                                      # Project dependency installation script
├── LICENSE                                              # Project open source license
├── OAT.xml                                              # Open source compliance check configuration
├── README.md                                            # Project overview
├── README_en.md                                         # English project overview
├── SECURITY.md                                          # Project security statement
├── SECURITY_en.md                                       # English security policy
├── Third_Party_Open_Source_Software_List.yaml           # List of third-party software dependencies
└── version.cmake                                        # Project version configuration
```
