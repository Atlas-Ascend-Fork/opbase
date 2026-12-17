# 公共接口返回码

公共接口的常见返回码涵盖成功、参数校验错误、运行时接口异常和API内部异常等场景，可以通过[aclGetRecentErrMsg接口](https://hiascend.com/document/redirect/CannCommunityruntimeapiaclGetRecentErrMsg)获取异常信息，可以根据报错提示排查问题或者提交[issue](https://gitcode.com/cann/opbase/issues)。

**表 1** 返回状态码

| 状态码名称 | 状态码值 | 状态码说明 |
| --- | --- | --- |
| ACLNN_SUCCESS | 0 | 成功。 |
| ACLNN_ERR_PARAM_NULLPTR | 161001 | 参数校验错误，参数中存在非法的nullptr。 |
| ACLNN_ERR_PARAM_INVALID | 161002 | 参数校验错误，如输入的两个数据类型不满足输入类型推导关系。 |
| ACLNN_ERR_RUNTIME_ERROR | 361001 | API内部调用NPU Runtime的接口异常。 |
| ACLNN_ERR_INNER_XXX | 561xxx | API发生内部异常。常见的内部异常场景如下：<br>   - 561101（ACLNN_ERR_INNER_CREATE_EXECUTOR）：API内部创建aclOpExecutor失败（可能因为操作系统异常）。<br>  - 561102（ACLNN_ERR_INNER_NOT_TRANS_EXECUTOR）：API内部未调用uniqueExecutor ReleaseTo。<br>  - 561103（ACLNN_ERR_INNER_NULLPTR）：aclnn API内部发生异常，出现了nullptr的异常。 |
