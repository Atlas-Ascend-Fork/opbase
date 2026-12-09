# Reserved APIs

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:33:47.787Z pushedAt=2026-12-01T08:17:17.338Z nl=2 -->

This section lists the reserved APIs related to format and their functions. These APIs may change or be deprecated in the future. They are not recommended for use and require no attention.

**Table 1** API list

| API | Function |
| --- | --- |
| ToFormat(const std::string &formatStr) | Converts a string to `Format`. |
| ToString(Format format) | Converts `Format` to a string. |
| GetSubFormat(int32_t format) | Obtains the `SubFormat` of a specified `Format`. |
| GetSubFormat(Format format) | Obtains the `SubFormat` of a specified `Format`. |
| HasSubFormat(int32_t format) | Obtains the `SubFormat` of a specified `Format`. |
| GetC0Format(int32_t format) | Obtains the `C0Format` of a specified `Format`. |
| HasC0Format(int32_t format) | Checks if a `Format` has a `C0Format`. |
| GetFormatFromSub(int32_t primaryFormat, int32_t subFormat) | Generates a `Format` using the specified `PrimaryFormat` and `SubFormat`. |
