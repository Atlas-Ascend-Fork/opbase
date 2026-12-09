# build Parameters

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:52:06.593Z pushedAt=2026-12-01T08:17:17.753Z nl=2 -->

## Introduction

`build.sh` is the build script of this project. It is located in the project root directory by default. It automatically compiles, links, and configures the source code, and finally generates executable files, library files, or other target files that can be installed or run directly. Specifically, the script implements multiple functions by configuring different parameters, including compiling the opbase package and running unit tests.

## Instructions

1. **Environment variables**

   Before using the build command, ensure that the environment variables have taken effect, especially in a newly opened terminal window.

   ```bash
   # Install to the default path, using the root user as an example.
   source /usr/local/Ascend/cann/set_env.sh
   ```

2. **Command format**

   Using source code build as an example, the build command format is as follows:

   ```bash
   bash build.sh
   ```

   For the meanings of all parameters, see [Parameters](#parameters). Select appropriate parameters based on the actual situation.

## Parameters

build.sh supports multiple functions. Run the following command to view all function parameters.

```bash
bash build.sh --help
```

The following table describes the parameters in detail:

| Parameter           | Required/Optional | Parameters                                                       |
|---------------------|-------|------------------------------------------------------------|
| -j${n}              | Optional    | Specifies the number of compilation threads. ${n} is the specific number of threads, and the default value is 8 (for example, -j8). If the number of threads exceeds the number of CPU cores, it is automatically adjusted to the number of CPU cores. |
| --verbose,-v        | Optional    | Views the CMake compilation configuration information.                                             |
| -O${n}              | Optional    | Specifies the compilation optimization level. Supports O0/O1/O2/O3 (for example, -O3). ${n} is the optimization level identifier.                 |
| -u                  | Optional    | Enables the unit test (UT) compilation mode and compiles all UT targets.                                   |
| --help,-h           | Optional    | Prints the script help information.                                                |
| --build-type        | Optional    | Enables the debug mode. Optional types: Release/Debug. The default is Release.                                                    |
| --cov               | Optional    | Runs UT and generates a code coverage report. Depends on the lcov tool. For instructions, see [Quick Start](../../QUICKSTART_en.md#run-compiled-ut-cases-separately).                    |
| --noexec            | Optional    | Only compiles the unit test binary files and does not automatically run the compiled UT executable files.                             |
| --make_clean    | Optional    | Performs a full cleanup operation (deletes all compilation-related files). The script exits after the operation.                              |
| --cann_3rd_lib_path | Optional    | The directory where third-party libraries are stored in offline compilation scenarios.                            |
| --pkg               | Optional    | Generates the installation package.                           |
| --pkg-type=`<TYPE>` | Optional    | Specifies the installation package type. Optional types: run/rpm/deb/all. The default is run. |
| --asan              | Optional    | Enables the host-side ASAN (AddressSanitizer) memory detection function.                            |
