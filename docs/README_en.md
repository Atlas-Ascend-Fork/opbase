# Documentation Center

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:59:35.483Z pushedAt=2026-12-01T08:17:17.915Z nl=2 -->

## Directory Structure

The `docs` directory structure is described as follows:

```text
├── en
  ├── api                                # API documentation
  ├── appendix                           # Appendix documentation, such as basic concepts and directory structure
  ├── figures                            # Image directory
  ├── ...
  ├── install                            # Installation and deployment documentation
├── CONTRIBUTING_DOCS.md                 # Documentation contribution guide
├── QUICKSTART.md                        # Quick start guide
└── README.md
```

## Advanced Tutorials

### Guide Documentation

The basic framework capabilities and public dependencies provided by this project are used during operator call and development. The guides related to the opbase framework are as follows:

| Documentation                                                         | Description                                                         |
| ------------------------------------------------------------ | ------------------------------------------------------------ |
| [Operator Call Guide](https://gitcode.com/cann/ops-math/blob/master/docs/README_en.md) | Provides the call methods and processes of the operator libraries, including aclnn APIs, graph mode calls, etc.<br>The call guides of the math, nn, cv, and transformer operator libraries are basically the same. The math repository is used as an example. |
| [Operator Development Guide](https://gitcode.com/cann/ops-math/blob/master/docs/README_en.md) | Provides the development process and deliverables of AI Core/AI CPU operators.<br>The development guides of the math, nn, cv, and transformer operator libraries are basically the same. The math repository is used as an example. |
| aclnn API Development Guide                                            | **Under development**. Stay tuned for more or contact us.                           |

### API Documentation

The APIs in the opbase library are the framework APIs that all operator libraries depend on. They provide various types of basic operator scheduling frameworks and public capabilities (for example, log retrieval and tiling-related APIs).

| Category | Description | Header File |
| ------------- |-------|-------|
| [aclnn common APIs](en/api/nnopbase/aclnn/0_aclnn_meta_api.md) |Calling aclnn APIs depends on framework basic APIs, structures, and other Meta APIs, for example, creation/release of objects such as aclTensor/aclScalar, and retrieval and setting of various types of attribute information.|`${INSTALL_DIR}/include/aclnn/acl_meta.h`|
| [nnopbase APIs](en/api/nnopbase/opdev/0_opdev_api_list.md) |Developing aclnn APIs depends on framework public scheduling and management APIs, for example, those for aclnn cache and workspace reuse.|`${INSTALL_DIR}/include/aclnn/opdev/*.h`|
| [op_common APIs](en/api/op_common/0_op_common_list.md) |Provide public logging capabilities of the op_common framework for calling or developing operators, such as Metadef and Log.|`${INSTALL_DIR}/include/op_common/*.h`|

When calling opbase APIs, include the dependent header files. The reference paths are shown in the preceding table. Replace `${INSTALL_DIR}` with the storage path after CANN software installation. For the root user, the default path after installation is `/usr/local/Ascend/cann`.

### More Documentation

| Documentation                                                         | Description                                                         |
| ------------------------------------------------------------ | ------------------------------------------------------------ |
| [Precision Evaluation Standard for Open-Source Operators](en/ops_precision_standard/mixed_tolerance_standard.md) | Provides operator precision specifications that comply with the **open-source contribution guidelines** for operators developed based on the simple engineering framework. |
| [nnopbase Error Codes](en/error_code/Nnopbase-Errors/Nnopbase-Errors.md)/[Operator Error Codes](en/error_code/Operator-Errors/Operator-Errors.md) |  Sorts out the format definition, causes, and solutions of common operator error codes for operator O&M and diagnosis.  |

## Appendix

### Basic Concepts

- **Level-0 APIs**

  Abbreviated as L0 APIs, they represent the host-side APIs for calling a single kernel. They provide fine-grained APIs (single-kernel dispatch), basic structures (such as tensor definition), and public basic capabilities (such as workspace reuse and engine scheduling) for operator API development. Upper-layer applications or L2 APIs can achieve high-performance computation through quick assembly of L0 APIs.

  The return type of L0 APIs is the tensor type structure, such as aclTensor\*, std::tuple\<aclTensor\*, aclTensor\*\>, aclTensorList\*. The last parameter is fixed to aclOpExecutor \*executor, and its type and name are immutable. An example is as follows:

  ```Cpp
  aclTensor* AddNd(aclTensor *x1, aclTensor *x2, aclOpExecutor *executor)
  ```

  The namespace of L0 APIs is "namespace l0op", and the API name is "\$\{op\_type\}\$\{format\}\$\{dtype\}", where \$\{op\_type\} is the operator name, \$\{format\} is the operator input/output data format, and \$\{dtype\} is the operator input/output data type (for non-conventional input/output data types, the data type matching relationship is required). A call example is as follows:

  ```Cpp
  l0op::AddNd                          //The Add operator input is computed in ND format.
  l0op::MatMulNdFp162Fp32              //MatMul operator input and output are both computed in ND format, and 2 represents "To", indicating fp16 input and fp32 output.
  l0op::MatMulNzFp162Fp16              //MatMul operator input and output are both computed in NZ format, and 2 represents "To", indicating both input and output are fp16.
  ```

- **Level-2 APIs**

  Abbreviated as L2 APIs, they are a high-level encapsulation of the L0 APIs (internally implemented by calling single or multiple L0 APIs to achieve more flexible functions). They represent a higher-level type of host-side APIs (**aclnn APIs are generally called L2 APIs**). This type of APIs allows you to call a single operator, without the need to understand the internal implementation logic of the operator.

  The return type of L2 APIs is aclnnStatus. It generally includes the "two-phase API" for getting workspaceSize and executing the operator:

  ```Cpp
  aclnnStatus aclnnXxxGetWorkspaceSize(const aclTensor *src, ..., aclTensor *out, ..., uint64_t *workspaceSize, aclOpExecutor **executor);
  aclnnStatus aclnnXxx(void *workspace, uint64_t workspaceSize, aclOpExecutor *executor, aclrtStream stream);
  ```

  - The last two parameters of aclnnXxxGetWorkspaceSize are fixed to \(uint64\_t \*workspaceSize, aclOpExecutor \*\*executor\), and their names and types are immutable.
  - The parameters of aclnnXxx APIs are fixed to \(void \*workspace, uint64\_t workspaceSize, aclOpExecutor \*executor, aclrtStream stream\).

  aclnnXxxGetWorkspaceSize is the first-phase API. It calculates how much workspace memory is required during this API call. After getting the workspaceSize required for this computation, allocate NPU memory according to workspaceSize, and then call the second-phase API aclnnXxx to execute the computation. "Xxx" represents the corresponding operator type, such as the Add operator.

  > **Note**:
  >
  > - `workspace` refers to the temporary memory required by the API to complete computation on the AI processor, in addition to input/output.
  >
  > - The two-phase API aclnnXxx\(...\) cannot be called repeatedly. The following call method causes an exception:
  >
  >   ```text
  >   aclnnXxxGetWorkspaceSize(...)
  >   aclnnXxx(...)
  >   aclnnXxx(...)
  >   ```

- **In-place operator APIs**

  Such APIs perform updates at the original address. During their computation, the input and output are at the same address to reduce unnecessary memory use. The name of the aclnn in-place operator APIs is generally defined as aclnnInplaceXxxGetWorkspaceSize (first-phase API) and aclnnInplaceXxx (second-phase API).

### build description

[build Parameters](en/appendix/build.md)
