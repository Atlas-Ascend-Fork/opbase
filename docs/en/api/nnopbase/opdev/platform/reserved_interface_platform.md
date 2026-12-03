# Reserved APIs

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:41:07.599Z pushedAt=2026-12-01T08:17:17.499Z nl=2 -->

The APIs described in this section are reserved and may be changed or deprecated in the future. Therefore, you are not advised to pay attention to or use these APIs.

**Table 1** API list

| API Definition | Function |
| --- | --- |
| PlatformInfo() | Works as the constructor of `PlatformInfo`. |
| PlatformInfo(int32_t deviceId) | Works as the constructor of `PlatformInfo`. |
| PlatformInfo(const PlatformInfo &other) | Works as the constructor of `PlatformInfo` for copying data. |
| PlatformInfo(const PlatformInfo &&other) | Works as the constructor of `PlatformInfo` for moving data. |
| SetPlatformImpl(PlatformInfoImpl *impl) | Sets the `PlatformInfoImpl` object of `PlatformInfo`. |
| GetDeviceId() | Obtains `deviceId` from `PlatformInfo`. |
| CheckSupport(SocSpec socSpec, SocSpecAbility ability) | Obtains `socSpec` from `PlatformInfo`. |
| GetCubeCoreNum() | Gets the number of Cube Cores from `PlatformInfo`. |
| GetVectorCoreNum() | Gets the number of Vector Cores from `PlatformInfo`. |
| Valid() | Checks whether the `PlatformInfo` object is valid. |
| GetPlatformInfos() | Obtains NPU platform information, including the AI processor model and parameters. |
| ToString(SocVersion socVersion) | Converts `SocVersion` to a string. |
| GetFftsPlusMode() | Checks whether the FFTS Plus mode is supported. |
