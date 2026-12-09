# Environment Deployment

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:59:01.679Z pushedAt=2026-12-01T08:29:11.230Z nl=2 -->

Before running this project, complete the basic environment setup by referring to the following steps. Ensure that the NPU driver, firmware, and CANN software (`Ascend-cann-toolkit`) have been installed.

## Environment Preparation

This project provides multiple methods to set up the Ascend environment. Select one as needed.

> **Note**: The compile-time and runtime states mentioned in this section are defined as follows. Select one according to actual conditions.
>
> - Compile-time state: For compiling this project only without running it, only the CANN toolkit package needs to be installed.
> - Runtime state: For running this project (compiling and running, or running only), the driver and firmware and the CANN toolkit package need to be installed.

|  Installation Method  |  Instruction  |  Use Case  |
| ----- | ------ | ------ |
|  CANNLab  | A one-stop cloud development platform that provides an online, ready-to-use Ascend environment, requiring no manual installation of the CANN package and dependencies, and supporting self-update. | Ideal for developers without Ascend devices|
|  Docker  | A Docker image is an efficient deployment method that comes with the CANN package and dependencies pre-integrated, and supports self-update.<br>Currently applicable only to Atlas A2 products, and only the Ubuntu OS. |Ideal for developers with Ascend devices who need to quickly set up the environment.|
|  Manual  | Manually install the CANN package and basic dependencies, which delivers high flexibility. |Ideal for developers with Ascend devices who want to manually install the CANN package or try the latest master branch capabilities.|

### Method 1: CANNLab

For developers without Ascend devices, use CANNLab directly, that is, the "**one-stop operator development platform**". This platform provides an online Ascend environment that can run directly. The essential driver, firmware, software packages, and dependencies are already installed in the environment, with no manual installation required.

> **Note**:
>
> - The CANN package version in the environment supports manual update. Before running, ensure that it matches the source code version. For more information, refer to [CANNLab Guide](https://gitcode.com/cann/cann-learning-hub/blob/master/docs/CANNLab_env_experience_guide.md).
> - CANNLab has two access methods: WebIDE and VSCode IDE (where developers can make the most of VS Code plugins).

1. Enter the open-source project and click **CANNLab**. Log in with an authenticated Huawei Cloud account. If you have not registered or authenticated, complete the process according to the prompts.

   <img src="../figures/cloud_ide.png" alt="Cloud platform"  width="750px" height="85px">

2. Create and start the cloud development environment according to the page prompts. Click **Connect** > **Web IDE** to enter the one-stop operator development platform. The source code resources of the open-source project are in the `/mnt/workspace` directory by default.

   <img src="../figures/web_ide.png" alt="Cloud platform"  width="1000px" height="280px">

### Method 2: Docker

For developers with Ascend devices, if you want to quickly set up the Ascend environment, use Docker image deployment.

> **Note**:
> The image file is large, and download takes some time. Wait patiently. For details about Docker command options, run `docker --help`.

1. **Install driver and firmware (runtime dependencies)**

    For the download and installation of the Ascend driver and firmware on the host, refer to the "Software Package Preparation" and "Installing the NPU Driver and Firmware" sections in the [CANN Software Installation Guide](https://www.hiascend.com/en/document/redirect/CannCommunityInstWizard). The driver and firmware are runtime dependencies. If only compiling operators, they can be skipped.

2. **Download the image**

   - Step 1: Log in to the host machine as the root user. Ensure that the Docker engine (version 1.11.2 or later) has been installed on the host machine.
   - Step 2: Pull the image with the pre-integrated CANN software package and the dependencies required by `opbase` from the [Ascend image repository](https://www.hiascend.com/en/developer/ascendhub/detail/17da20d1c2b6493cb38765adeba85884). The command is as follows. Select one according to the actual architecture:

      ```bash
      # Example: Pull the CANN development image for the Arm architecture.
      docker pull --platform=arm64 swr.cn-south-1.myhuaweicloud.com/ascendhub/cann:8.5.0-910b-ubuntu22.04-py3.10-ops
      # Example: Pull the CANN development image for the x86 architecture.
      docker pull --platform=amd64 swr.cn-south-1.myhuaweicloud.com/ascendhub/cann:8.5.0-910b-ubuntu22.04-py3.10-ops
      ```

3. **Run Docker**

    After pulling the image, start the container with specific arguments so that the Ascend devices of the host can be accessed inside the container.

    ```bash
    docker run --name cann_container --device /dev/davinci0 --device /dev/davinci_manager --device /dev/devmm_svm --device /dev/hisi_hdc -v /usr/local/dcmi:/usr/local/dcmi -v /usr/local/bin/npu-smi:/usr/local/bin/npu-smi -v /usr/local/Ascend/driver/lib64/:/usr/local/Ascend/driver/lib64/ -v /usr/local/Ascend/driver/version.info:/usr/local/Ascend/driver/version.info -v /etc/ascend_install.info:/etc/ascend_install.info -it swr.cn-south-1.myhuaweicloud.com/ascendhub/cann:8.5.0-910b-ubuntu22.04-py3.10-ops bash
    ```

    | Argument | Description | Note |
    | :--- | :--- | :--- |
    | `--name cann_container` | Specifies a name for the container for ease of management. | Customizable. |
    | `--device /dev/davinci0` | Maps the NPU of the host machine into the container. Multiple NPUs can be specified for mapping. | Must adapt to the actual conditions: `davinci0` corresponds to NPU 0 in the system. Run `npu-smi info` on the host machine first, and modify this number according to the device numbers displayed in the output (such as `NPU 0`, `NPU 1`).|
    | `--device /dev/davinci_manager` | Maps the NPU management interface. | - |
    | `--device /dev/devmm_svm` | Maps the device memory management interface. | - |
    | `--device /dev/hisi_hdc` | Maps the communication interface between the host and the device. | - |
    | `-v /usr/local/dcmi:/usr/local/dcmi` | Mounts the tools and libraries related to the Device Container Management Interface (DCMI). | - |
    | `-v /usr/local/bin/npu-smi:/usr/local/bin/npu-smi` | Mounts the `npu-smi` tool. | Enables running this command directly inside the container to query the NPU status and performance information.|
    | `-v /usr/local/Ascend/driver/lib64/:/usr/local/Ascend/driver/lib64/` | Key mount: Maps the NPU driver libraries of the host machine into the container. | - |
    | `-v /usr/local/Ascend/driver/version.info:/usr/local/Ascend/driver/version.info` | Mounts the driver version information file. | - |
    | `-v /etc/ascend_install.info:/etc/ascend_install.info` | Mounts the CANN software installation information file. | - |
    | `-it` | A combined argument of `-i` (interactive) and `-t` (allocating a pseudo-terminal). | - |
    | `swr.cn-south-1.myhuaweicloud.com/ascendhub/cann:8.5.0-910b-ubuntu22.04-py3.10-ops` | Specifies the Docker image to run. |Ensure that this image name and tag are exactly the same as the image you pulled through `docker pull`. |
    | `bash` | The command executed immediately after the container starts. | - |

### Method 3: Manual Installation

For developers with Ascend devices, if you want to manually set up the Ascend environment, refer to the following steps.

#### Install Software

- **Use case 1: Try the master branch capabilities or develop based on the master branch**

    1. **Install driver and firmware (runtime dependencies)**

        For the download and installation, refer to the "Prepare Software Package" and "Install the NPU Driver and Firmware" sections in the [CANN Software Installation Guide](https://www.hiascend.com/en/document/redirect/CannCommunityInstWizard). The driver and firmware are runtime dependencies. If only compiling operators, they can be skipped.

    2. **Install CANN Toolkit package**

        Click [here](https://ascend.devcloud.huaweicloud.com/artifactory/cann-run-mirror/software/master/), select the latest version, and download the corresponding package according to the product model and environment architecture. The installation command is as follows. For more guidance, refer to the [CANN Software Installation Guide](https://www.hiascend.com/en/document/redirect/CannCommunityInstWizard).

        ```bash
        # Ensure that you have the execute permissions for the installation package.
        chmod +x Ascend-cann-toolkit_${cann_version}_linux-${arch}.run
        # Installation command
        ./Ascend-cann-toolkit_${cann_version}_linux-${arch}.run --install --install-path=${install_path}
        ```

- **Use case 2: Try the released capabilities or develop based on the releases**

    Visit the [CANN download center](https://www.hiascend.com/en/cann/download), select a release (only CANN 8.5.0 and later versions are supported), and download the corresponding packages according to the product model and environment architecture. Finally, complete the installation by referring to the command provided on the web page.

#### Install Basic Dependencies

The basic dependencies of this project are as follows. Ensure that the version number requirements are met.

- Python >= 3.7.0 (recommended version <= 3.10)
- gcc >= 7.3.0
- CMake >= 3.16.0
- pigz (optional, improves packaging speed after installation, recommended version >= 2.4)
- dos2unix
- make
- patch
- GoogleTest (required only when executing UT, recommended version [release-1.11.0](https://github.com/google/googletest/releases/tag/release-1.11.0))
- lcov (optional, required only when running UT and viewing code coverage, that is, the `bash build.sh -u --cov` use case; the lcov software package also provides the genhtml tool.)

The above dependencies can be installed with one click through the project script. The operation steps are as follows:

1. Download the source code.

    Download the branch source code that matches the CANN version. The command is as follows. Replace \$\{tag\_version\} with the branch tag name.

    ```bash
    git clone -b ${tag_version} https://gitcode.com/cann/opbase.git
    cd opbase
    ```

2. Install dependencies.

    First install the above dependencies through the project root directory `install_deps.sh`. The command is as follows. If the system is not supported, refer to this file and adapt it on your own.

    ```bash
    bash install_deps.sh
    ```

## Environment Verification

After installing the CANN package, verify whether the environment and the driver are normal.

- **Check the NPU device**

    ```bash
    # Run npu-smi. If the device information is displayed normally, the driver is normal
    npu-smi info
    ```

- **Check the CANN version**

    ```bash
    # View the CANN toolkit package version information (default path installation). In the WebIDE use case, replace /usr/local with /home/developer
    cat /usr/local/Ascend/cann/${arch}-linux/ascend_toolkit_install.info
    ```

## Environment Variable Configuration

Select the appropriate command as needed to make the environment variables take effect.

```bash
# Install to the default path, using the root user as an example (for non-root users, replace /usr/local with ${HOME}).
source /usr/local/Ascend/cann/set_env.sh
# Install to a specified path.
# source ${install_path}/cann/set_env.sh
```
