# op_common API List

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:52:13.548Z pushedAt=2026-12-01T08:17:17.756Z nl=2 -->

The op_common module provides common capabilities for developing and calling CANN operators, covering both built-in and custom operator scenarios. These capabilities include log printing, mathematical computation, platform information query, shape derivation, AI Core configuration registration, and executing Aclnn APIs in graph scenarios. The APIs in this chapter are classified by module, in one-to-one correspondence with the op_common header file directory structure.

- **Key API categories**:

  - `aicpu_common`: common APIs of the AI CPU module.
  - `log`: common APIs of the log module.
  - `op_graph`: common APIs of the graph deliverable of operators.
  - `op_host`: common APIs of the host deliverable of operators.
  - `op_kernel`: common APIs of the kernel deliverable of AI Core operators.

- **API description**:

  - Positioning: APIs with detailed parameter descriptions are official APIs and remain backward compatible across versions; APIs without detailed parameter descriptions are reserved APIs and require no attention for now.
  - Header file path: The header files of the APIs in this chapter are generally located in the `${INSTALL_DIR}/include` directory. Include the required header files as appropriate when calling the APIs. \$\{INSTALL\_DIR\} indicates the path after CANN software installation. For example, when installed by user root, the path is `/usr/local/Ascend/cann`.

**Table 1** op\_common APIs

<table><thead>
  <tr>
    <th>Category</th>
    <th>API</th>
    <th>Description</th>
    <th>Header File</th>
  </tr></thead>
<tbody>
  <tr>
    <td rowspan="44">log</td>
    <td><a href='log/OP_LOGE.md'>OP_LOGE</a></td>
    <td>Prints an operator ERROR log.</td>
    <td rowspan="44">op_common/log/log.h</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGD.md'>OP_LOGD</a></td>
    <td>Prints an operator DEBUG log.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGI.md'>OP_LOGI</a></td>
    <td>Prints an operator INFO log.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGW.md'>OP_LOGW</a></td>
    <td>Prints an operator WARNING log.</td>
  </tr>
  <tr>
    <td><a href='log/OP_CHECK_IF.md'>OP_CHECK_IF</a></td>
    <td>Outputs a log and executes the return expression when the condition is met.</td>
  </tr>
  <tr>
    <td><a href='log/OP_CHECK_NULL_WITH_CONTEXT.md'>OP_CHECK_NULL_WITH_CONTEXT</a></td>
    <td>Validates whether the passed pointer is nullptr according to the passed context.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_WITH_INVALID_INPUT_SHAPE.md'>OP_LOGE_WITH_INVALID_INPUT_SHAPE</a></td>
    <td>Records and reports an operator input shape validation error and reports the EZ0001 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_WITH_INVALID_ATTR.md'>OP_LOGE_WITH_INVALID_ATTR</a></td>
    <td>Records and reports an operator attribute value validation error and reports the EZ0002 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_WITH_INVALID_ATTR_SIZE.md'>OP_LOGE_WITH_INVALID_ATTR_SIZE</a></td>
    <td>Records and reports an operator attribute size validation error and reports the EZ0003 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_WITH_INVALID_INPUT.md'>OP_LOGE_WITH_INVALID_INPUT</a></td>
    <td>Records and reports an operator input parameter null validation error and reports the EZ0004 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_WITH_INVALID_INPUT_SHAPESIZE.md'>OP_LOGE_WITH_INVALID_INPUT_SHAPESIZE</a></td>
    <td>Records and reports an operator input shape size validation error and reports the EZ0005 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_WITH_INVALID_INPUT_FORMAT.md'>OP_LOGE_WITH_INVALID_INPUT_FORMAT</a></td>
    <td>Records and reports an operator input format validation error and reports the EZ0006 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_WITH_INVALID_INPUT_DTYPE.md'>OP_LOGE_WITH_INVALID_INPUT_DTYPE</a></td>
    <td>Records and reports an operator input data type validation error and reports the EZ0007 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_SHAPE.md'>OP_LOGE_FOR_INVALID_SHAPE</a></td>
    <td>Records and reports a parameter shape validation error and reports the EZ0008 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_SHAPE_WITH_REASON.md'>OP_LOGE_FOR_INVALID_SHAPE_WITH_REASON</a></td>
    <td>Records and reports a parameter shape validation error (with reason) and reports the EZ0009 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_SHAPES_WITH_REASON.md'>OP_LOGE_FOR_INVALID_SHAPES_WITH_REASON</a></td>
    <td>Records and reports a multiple parameter shape validation error (with reason) and reports the EZ0010 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_SHAPEDIM.md'>OP_LOGE_FOR_INVALID_SHAPEDIM</a></td>
    <td>Records and reports a parameter shape dimension validation error and reports the EZ0011 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_SHAPEDIM_WITH_REASON.md'>OP_LOGE_FOR_INVALID_SHAPEDIM_WITH_REASON</a></td>
    <td>Records and reports a parameter shape dimension validation error (with reason) and reports the EZ0012 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_SHAPEDIMS_WITH_REASON.md'>OP_LOGE_FOR_INVALID_SHAPEDIMS_WITH_REASON</a></td>
    <td>Records and reports a multiple parameter shape dimension validation error (with reason) and reports the EZ0013 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_SHAPESIZE.md'>OP_LOGE_FOR_INVALID_SHAPESIZE</a></td>
    <td>Records and reports a parameter shape size validation error and reports the EZ0014 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_SHAPESIZE_WITH_REASON.md'>OP_LOGE_FOR_INVALID_SHAPESIZE_WITH_REASON</a></td>
    <td>Records and reports a parameter shape size validation error (with reason) and reports the EZ0015 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_SHAPESIZES_WITH_REASON.md'>OP_LOGE_FOR_INVALID_SHAPESIZES_WITH_REASON</a></td>
    <td>Records and reports a multiple parameter shape size validation error (with reason) and reports the EZ0016 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_FORMAT.md'>OP_LOGE_FOR_INVALID_FORMAT</a></td>
    <td>Records and reports a parameter format validation error and reports the EZ0017 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_FORMATS_WITH_REASON.md'>OP_LOGE_FOR_INVALID_FORMATS_WITH_REASON</a></td>
    <td>Records and reports a multiple parameter format validation error (with reason) and reports the EZ0018 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_DTYPE.md'>OP_LOGE_FOR_INVALID_DTYPE</a></td>
    <td>Records and reports a parameter data type validation error and reports the EZ0019 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_DTYPE_WITH_REASON.md'>OP_LOGE_FOR_INVALID_DTYPE_WITH_REASON</a></td>
    <td>Records and reports a parameter data type validation error (with reason) and reports the EZ0020 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_DTYPES_WITH_REASON.md'>OP_LOGE_FOR_INVALID_DTYPES_WITH_REASON</a></td>
    <td>Records and reports a multiple parameter data type validation error (with reason) and reports the EZ0021 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_TENSORNUM.md'>OP_LOGE_FOR_INVALID_TENSORNUM</a></td>
    <td>Records and reports a parameter tensor count validation error and reports the EZ0022 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_TENSORNUMS_WITH_REASON.md'>OP_LOGE_FOR_INVALID_TENSORNUMS_WITH_REASON</a></td>
    <td>Records and reports a multiple parameter tensor count validation error (with reason) and reports the EZ0023 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_VALUE.md'>OP_LOGE_FOR_INVALID_VALUE</a></td>
    <td>Records and reports a parameter value validation error and reports the EZ0024 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_LISTSIZE.md'>OP_LOGE_FOR_INVALID_LISTSIZE</a></td>
    <td>Records and reports a parameter list size validation error and reports the EZ0025 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_VALUE_WITH_REASON.md'>OP_LOGE_FOR_INVALID_VALUE_WITH_REASON</a></td>
    <td>Records and reports a parameter value validation error (with reason) and reports the EZ0026 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_VALUES_WITH_REASON.md'>OP_LOGE_FOR_INVALID_VALUES_WITH_REASON</a></td>
    <td>Records and reports a multiple parameter value validation error (with reason) and reports the EZ0027 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_STRIDE.md'>OP_LOGE_FOR_INVALID_STRIDE</a></td>
    <td>Records and reports a parameter stride validation error and reports the EZ0028 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_FILE_PATH.md'>OP_LOGE_FOR_FILE_PATH</a></td>
    <td>Records and reports an invalid file path error and reports the EZ0029 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_FILE_OPEN.md'>OP_LOGE_FOR_FILE_OPEN</a></td>
    <td>Records and reports a file open failure error and reports the EZ0030 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_FILE_PARSE.md'>OP_LOGE_FOR_FILE_PARSE</a></td>
    <td>Records and reports a file parse failure error and reports the EZ0031 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_CONFIG.md'>OP_LOGE_FOR_INVALID_CONFIG</a></td>
    <td>Records and reports an invalid configuration item value error and reports the EZ0032 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_CONFIG_WITH_REASON.md'>OP_LOGE_FOR_INVALID_CONFIG_WITH_REASON</a></td>
    <td>Records and reports an invalid configuration item value error (with reason) and reports the EZ0033 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_CONFIGS_WITH_REASON.md'>OP_LOGE_FOR_INVALID_CONFIGS_WITH_REASON</a></td>
    <td>Records and reports an invalid multiple configuration item value error (with reason) and reports the EZ0034 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_FORMAT_WITH_REASON.md'>OP_LOGE_FOR_INVALID_FORMAT_WITH_REASON</a></td>
    <td>Records and reports a parameter format validation error (with reason) and reports the EZ0035 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_GRAPH_NODE.md'>OP_LOGE_FOR_INVALID_GRAPH_NODE</a></td>
    <td>Records and reports an invalid graph node error and reports the EZ0036 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_ARGUMENT_WITH_REASON.md'>OP_LOGE_FOR_INVALID_ARGUMENT_WITH_REASON</a></td>
    <td>Records and reports an invalid parameter error (with reason) and reports the EZ0037 error code.</td>
  </tr>
  <tr>
    <td><a href='log/OP_LOGE_FOR_INVALID_LISTSIZE_WITH_REASON.md'>OP_LOGE_FOR_INVALID_LISTSIZE_WITH_REASON</a></td>
    <td>Records and reports a parameter list size validation error (with reason) and reports the EZ0038 error code.</td>
  </tr>
  <tr>
    <td rowspan="2">op_graph</td>
    <td><a href='op_graph/CANN_OPS_OPB_SYN_EXEC_ACLNN.md'>CANN_OPS_OPB_SYN_EXEC_ACLNN</a></td>
    <td>General execution API for aclnn API in graph use cases (synchronous API). Internally calls the two-phase execution serially.</td>
    <td rowspan="2">op_common/op_graph/op_fallback.h</td>
  </tr>
  <tr>
    <td><a href='op_graph/CANN_OPS_OPB_ASYN_EXEC_ACLNN.md'>CANN_OPS_OPB_ASYN_EXEC_ACLNN</a></td>
    <td>General execution API for aclnn API in graph use cases (asynchronous API). Internally calls the first-phase API and registers the second phase with the GE context.</td>
  </tr>
  <tr>
    <td rowspan="25">op_host</td>
    <td><a href='op_host/FloorDiv.md'>FloorDiv</a></td>
    <td>Performs downward rounding division.</td>
    <td rowspan="5">op_common/op_host/util/math_util.h</td>
  </tr>
  <tr>
    <td><a href='op_host/FloorAlign.md'>FloorAlign</a></td>
    <td>Aligns downward with align as the unit.</td>
  </tr>
  <tr>
    <td><a href='op_host/CeilDiv.md'>CeilDiv</a></td>
    <td>Performs upward rounding division.</td>
  </tr>
  <tr>
    <td><a href='op_host/CeilAlign.md'>CeilAlign</a></td>
    <td>Aligns upward with align as the unit.</td>
  </tr>
  <tr>
    <td><a href='op_host/IsFloatEqual.md'>IsFloatEqual</a></td>
    <td>Determines whether two float or double values are equal.</td>
  </tr>
  <tr>
    <td><a href='op_host/GetAivCoreNum.md'>GetAivCoreNum</a></td>
    <td>Gets the number of AI Vector cores on the platform.</td>
    <td rowspan="11">op_common/op_host/util/platform_util.h</td>
  </tr>
  <tr>
    <td><a href='op_host/GetAicCoreNum.md'>GetAicCoreNum</a></td>
    <td>Gets the number of AI Cube cores on the platform.</td>
  </tr>
  <tr>
    <td><a href='op_host/GetUbSize.md'>GetUbSize</a></td>
    <td>Gets the UB (Unified Buffer) space size on the platform, in bytes.</td>
  </tr>
  <tr>
     <td><a href='op_host/GetUbBlockSize.md'>GetUbBlockSize</a></td>
    <td>Gets the block unit size of the UB (Unified Buffer) on the platform, in bytes.</td>
  </tr>
  <tr>
     <td><a href='op_host/GetVRegSize.md'>GetVRegSize</a></td>
    <td>Gets the size of the vector register on the platform, in bytes.</td>
  </tr>
  <tr>
     <td><a href='op_host/GetSimtMaxThreadNum.md'>GetSimtMaxThreadNum</a></td>
    <td>Gets the maximum number of SIMT threads on the platform.</td>
  </tr>
  <tr>
     <td><a href='op_host/GetSimtMaxDCacheSize.md'>GetSimtMaxDCacheSize</a></td>
    <td>Gets the maximum SIMT DCache size on the platform, in bytes.</td>
  </tr>
  <tr>
     <td><a href='op_host/GetCacheLineSize.md'>GetCacheLineSize</a></td>
    <td>Gets the Cache Line size on the platform, in bytes.</td>
  </tr>
  <tr>
     <td><a href='op_host/GetSectorCacheLineSize.md'>GetSectorCacheLineSize</a></td>
    <td>Gets the Sector Cache Line size on the platform, in bytes.</td>
  </tr>
  <tr>
     <td><a href='op_host/GetNddmaDcacheSize.md'>GetNddmaDcacheSize</a></td>
    <td>Gets the NDDMA DCache size on the platform, in bytes.</td>
  </tr>
  <tr>
     <td><a href='op_host/GetWorkspaceSize.md'>GetWorkspaceSize</a></td>
    <td>Gets the LibApi Workspace size on the platform, in bytes.</td>
  </tr>
  <tr>
    <td><a href='op_host/SetUnknownRank.md'>SetUnknownRank</a></td>
    <td>Sets the input shape to a dynamic shape with an unknown dimension.</td>
    <td rowspan="4">op_common/op_host/util/shape_util.h</td>
  </tr>
  <tr>
    <td><a href='op_host/IsUnknownRank.md'>IsUnknownRank</a></td>
    <td>Checks whether the input shape is a shape with an unknown dimension.</td>
  </tr>
  <tr>
    <td><a href='op_host/SetUnknownShape.md'>SetUnknownShape</a></td>
    <td>Sets the dimension of the input shape to a known rank, with each axis length set to an unknown value.</td>
  </tr>
  <tr>
    <td><a href='op_host/IsUnknownShape.md'>IsUnknownShape</a></td>
    <td>Checks whether each axis length of the input shape is an unknown value.</td>
  </tr>
  <tr>
     <td><a href='op_host/InferShape4Broadcast.md'>InferShape4Broadcast</a></td>
    <td>InferShape method for broadcast operators.</td>
    <td rowspan="2">op_common/op_host/infershape_broadcast_util.h</td>
  </tr>
  <tr>
     <td><a href='op_host/BroadcastShape.md'>BroadcastShape</a></td>
    <td>Derives the output shape after broadcast according to the input tensor shape.</td>
  </tr>
  <tr>
     <td><a href='op_host/InferShape4Elewise.md'>InferShape4Elewise</a></td>
    <td>InferShape method for elewise operators.</td>
    <td rowspan="1">op_common/op_host/infershape_elewise_util.h</td>
  </tr>
  <tr>
     <td><a href='op_host/InferShape4Reduce.md'>InferShape4Reduce</a></td>
    <td>InferShape method for reduce operators.</td>
    <td rowspan="1">op_common/op_host/infershape_reduce_util.h</td>
  </tr>
  <tr>
    <td><a href='op_host/AddConfigByArch.md'>AddConfigByArch</a></td>
    <td>Registers AI Core configurations for operators in batches by NPU architecture.</td>
    <td rowspan="1">op_common/op_host/util/op_arch_helper.h</td>
  </tr>
  <tr>
    <td><a href='reserved_interface_op_common.md'>Reserved APIs</a></td>
    <td>-</td>
    <td>Reserved APIs. No attention is required for now.</td>
    <td>
      <ul>
        <li>op_common/op_host/*.h</li>
        <li>op_common/op_kernel/*.h</li>
        <li>op_common/op_graph/*.h</li>
      </ul></td>
  </tr>
</tbody>
</table>
