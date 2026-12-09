# Reserved APIs

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:32:08.205Z pushedAt=2026-12-01T08:17:17.301Z nl=2 -->

The following APIs are reserved and may be changed or deprecated in the future. Therefore, developers are not advised to use them and do not need to pay attention to them.

**Table 1** API list

| API | Function |
| --- | --- |
| ToDataType(const std::string &dataTypeStr) | Converts the given string to `op::DataType` (`ge::DataType`). |
| CalcShapeBytes(int64_t size, DataType dataType, bool ceil=false) | Calculates the total size based on the given shape size and data type. |
