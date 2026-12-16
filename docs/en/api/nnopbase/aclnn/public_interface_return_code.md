# Common API Return Codes

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:22:40.089Z pushedAt=2026-12-01T08:17:17.097Z nl=2 -->

The below table describes the common return codes. To obtain error messages, obtain the exception information through the [aclGetRecentErrMsg API](https://hiascend.com/en/document/redirect/CannCommunityruntimeapiaclGetRecentErrMsg). You can troubleshoot the problem based on the error message or submit an [issue](https://gitcode.com/cann/opbase/issues).

**Table 1** Return status codes

| Status Code | Value | Description |
| --- | --- | --- |
| ACLNN_SUCCESS | 0 | Success. |
| ACLNN_ERR_PARAM_NULLPTR | 161001 | Parameter verification error. Nullptr exists. |
| ACLNN_ERR_PARAM_INVALID | 161002 | Parameter verification error. For example, the two input data types do not meet the data type deduction requirements. |
| ACLNN_ERR_RUNTIME_ERROR | 361001 | An exception occurs when the API internally calls an NPU runtime API. |
| ACLNN_ERR_INNER_XXX | 561xxx | Internal API exception. Common internal exceptions are as follows:<br>   - 561101 (ACLNN_ERR_INNER_CREATE_EXECUTOR): The API fails to create `aclOpExecutor` (Possible cause: OS exception).<br>  - 561102 (ACLNN_ERR_INNER_NOT_TRANS_EXECUTOR): The API does not call `uniqueExecutorReleaseTo` internally.<br>  - 561103 (ACLNN_ERR_INNER_NULLPTR): In the aclnn API, nullptr occurs. |
