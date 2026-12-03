# Quick Start

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T08:00:13.229Z pushedAt=2026-12-01T08:17:17.918Z nl=2 -->

Before getting started, refer to the README of this project to complete environment setup and source code download (skipped in this section).

Note: View all command parameters through `bash build.sh --help`. For parameter descriptions, see [build Parameters](./en/appendix/build.md#build-parameters).

## Build from Source Code

### Install Build Tools

> **Note**: For CANNLab or a Docker environment, the build tools required for source code compilation are installed by default. No need to manually install them. You can skip the operations in this section.

First ensure that the basic library dependencies of the build environment are installed. Note that the version number requirements must be met.

- Python >= 3.7.0
- gcc >= 7.3.0
- g++ >= 7.3.0
- CMake >= 3.16.0
- pigz (optional, which improves packaging speed after installation. Recommended version >= 2.4)
- patch >= 2.7 (used to patch third-party source code, such as protobuf)
- dos2unix
- git

The above dependencies can be installed in one click using the project root directory `install_deps.sh`. The command is as follows. If the system is not supported, refer to the file to adapt it accordingly.

```bash
bash install_deps.sh
```

### Installing Third-Party Dependencies

> **Note**: For CANNLab or Docker environments, the network is available by default. During compilation, third-party dependencies are automatically downloaded, and no manual installation is needed. You can skip the operations in this chapter.

The third-party open-source software that the compilation process of this project depends on is listed as follows:

| Open-Source Software   | Version       | Download Address                                                     |
| ---------- | ---------- | ------------------------------------------------------------ |
| json       | 3.11.3     | [json-3.11.3.tar.gz](https://cann-3rd.obs.cn-north-4.myhuaweicloud.com/json/json-3.11.3.tar.gz) |
| makeself   | 2.5.0      | [makeself-release-2.5.0-patch1.tar.gz](https://gitcode.com/cann-src-third-party/makeself/releases/download/release-2.5.0-patch1.0/makeself-release-2.5.0-patch1.tar.gz) |
| eigen      | 5.0.0      | [eigen-5.0.0.tar.gz](https://gitcode.com/cann-src-third-party/eigen/releases/download/5.0.0-h0.trunk/eigen-5.0.0.tar.gz) |
| protobuf   | 25.1       | [protobuf-25.1.tar.gz](https://cann-3rd.obs.cn-north-4.myhuaweicloud.com/protobuf/protobuf-25.1.tar.gz) |
| abseil-cpp | 20230802.1 | [abseil-cpp-20230802.1.tar.gz](https://cann-3rd.obs.cn-north-4.myhuaweicloud.com/abseil-cpp/abseil-cpp-20230802.1.tar.gz) |
| cann-cmake | master-057 | [cmake-master-057.tar.gz](https://raw.gitcode.com/cann/cmake/archive/refs/heads/master-057.tar.gz) |

If your compilation environment can access the network, refer to [Online Compilation](#online-compilation). The build script will automatically download third-party software online. Otherwise, refer to [Offline Compilation](#offline-compilation) to manually download third-party software.

### Online Compilation

If compiling in an environment with internet access, third-party dependencies will be automatically installed during compilation. You don't need to manually install them. Specifically:

1. **Compile the opbase package**

    Enter the project root directory and execute the following build command:

    ```bash
    bash build.sh --pkg [-j${n}]
    # Example: bash build.sh --pkg -j16
    ```

    - -j (optional): Specify the number of build threads. The default value is 8, which speeds up the build. If it exceeds the number of CPU cores, it will automatically adjust to the number of CPU cores.

    If the following information is displayed, the build is successful.

    ```bash
    Self-extractable archive "cann-opbase_${cann_version}_linux-${arch}.run" successfully created.
    ```

    After successful build, the run package is stored under the `build_out` directory.

2. **Install the opbase package**

    ```bash
    ./build_out/cann-opbase_${cann_version}_linux-${arch}.run --full --install-path=${install_path}
    ```

    \$\{install\_path\} indicates the specified installation path. If not specified, the default installation path is `/usr/local/Ascend`. If specified, it is generally installed under the \$\{install\_path\} directory.

3. **(Optional) Uninstall the opbase package**

    ```bash
    # Uninstall command
    "${install_path}/cann/share/info/opbase/script/uninstall.sh"
    ```

### Offline Compilation

If compilation is performed in an environment without internet access, prepare the dependent third-party software in advance, and then perform source code compilation. The specific process is as follows:

1. **Download third-party dependencies**

    Download third-party software in advance in an online environment. The following methods are available. Select one as needed:

    - Method 1: Manually download according to the table provided in [Third-Party Software Dependencies](#installing-third-party-dependencies). If downloading from other addresses, note that the version numbers must be consistent.

    - Method 2: Download with one click through the [third_lib_download.py](../scripts/tools/third_lib_download.py) script. The script is in the `scripts/tools/` directory of this project. Download the script and execute the following command:

        ```bash
        python ${scripts_dir}/third_lib_download.py
        ```

        \$\{scripts\_dir\} indicates the script storage path. The downloaded third-party software packages are stored by default in the directory where the current script is located.

2. **Compile the operator package**

   Upload the downloaded third-party software to the offline environment. It can be stored in the `third_party` directory or a custom directory. **The former is recommended, and its build command is consistent with the command in online compilation.**

    - **third\_party directory** (recommended)

      Create a `third_party` directory in the project root directory (no need to create it if it already exists). Copy the third-party software to the specified directory. At this time, the build command is consistent with the online build command:

      ```bash
      bash build.sh --pkg [-j${n}]
      # Example: bash build.sh --pkg -j16
      ```

    - **Custom directory**

      Create a `${cann_3rd_lib_path}` directory at any location in the offline environment, and copy the third-party software to this directory. Ensure that you have the access permission for this directory.

        ```bash
      mkdir -p ${cann_3rd_lib_path}
        ```

      At this time, add `--cann_3rd_lib_path=${cann_3rd_lib_path}` to the online build command to specify the third-party software path. Assuming the path is `/path/cann_3rd_lib_path`, the build command is as follows:

      ```bash
      bash build.sh --pkg --cann_3rd_lib_path=${cann_3rd_lib_path} [-j${n}]
      # bash build.sh --pkg --cann_3rd_lib_path=/path/cann_3rd_lib_path -j16
      # bash build.sh --pkg --cann_3rd_lib_path=/path/cann_3rd_lib_path
      ```

3. **Install/uninstall the operator package**

    The operator packages obtained from offline and online compilation are the same. By default, they are stored in the `build_out` directory under the project root directory, and the install and uninstall commands are also the same. For details, see [Online Compilation](#online-compilation).

## Local Verification

After the source code package is deployed, execute UT/ST cases through `build.sh` in the project root directory to verify whether the project functions are normal.

> **Note**: Executing UT cases depends on the GoogleTest unit test framework. For details, visit the [GoogleTest website](https://google.github.io/googletest/advanced.html#running-a-subset-of-the-tests).

### Execute UT Cases

#### Build and Execute UT Cases

```bash
# Build and execute all UT cases.
bash build.sh -u
# Build all UT cases but do not execute them.
bash build.sh -u --noexec
# Execute UT cases and view coverage.
bash build.sh -u --cov
```

> **Note**: `--cov` generates code coverage reports and depends on lcov (including genhtml). If it has not been installed, install it through `sudo apt-get install -y lcov` (Debian/Ubuntu systems) or `sudo dnf install -y lcov` (RHEL/openEuler systems). You can also install it in one click through `install_deps.sh` in the project root directory. For details on basic dependencies, see [Installing Basic Dependencies](./en/install/quick_install.md#install-basic-dependencies).

After execution, the following content appears, indicating successful execution.

```bash
Global Global test environment tear-down
[==========] ${n} tests from ${m} test suites ran. (${x} ms total)
[  PASSED  ] ${n} tests.
Execute ops_base_ut successful.
```

#### Run Compiled UT Cases Separately

If UT compilation is complete (through `bash build.sh -u` or `bash build.sh -u --noexec`), you can directly run the generated test binary files without recompiling.

```bash
# Set environment variables.
source ${ASCEND_HOME_PATH}/bin/setenv.bash
export LD_LIBRARY_PATH="$(pwd)/build/:$LD_LIBRARY_PATH"

# Run nnopbase UT cases.
(cd build/tests/nnopbase/ut && ./nnopbase_utest)

# Run op_common UT cases.
(cd build/tests/op_common && ./op_common_utest)
```

Here, `${ASCEND_HOME_PATH}` is the CANN installation path, which defaults to `/usr/local/Ascend/cann`.

> **Note**: GoogleTest supports filtering specified test cases through command-line arguments, for example `./nnopbase_utest --gtest_filter=TestSuiteName.TestCaseName`. For more usage, see the [GoogleTest documentation](https://google.github.io/googletest/advanced.html#running-a-subset-of-the-tests).
