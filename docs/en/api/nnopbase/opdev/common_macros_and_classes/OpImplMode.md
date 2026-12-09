# OpImplMode

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:27:04.239Z pushedAt=2026-12-01T08:17:17.197Z nl=2 -->

The OpImplMode enum class represents the precision mode of an operator. It is defined as follows:

```cpp
enum class OpImplMode : uint32_t {
    // ImplMode support OR operation
    IMPL_MODE_DEFAULT = 0x1,
    IMPL_MODE_HIGH_PERFORMANCE = 0x2,
    IMPL_MODE_HIGH_PRECISION = 0x4,
    IMPL_MODE_SUPER_PERFORMANCE = 0x8,
    IMPL_MODE_SUPPORT_OUT_OF_BOUND_INDEX = 0x10,
    IMPL_MODE_ENABLE_FLOAT32_EXECUTION = 0x20,
    IMPL_MODE_ENABLE_HI_FLOAT32_EXECUTION = 0x40,
    IMPL_MODE_KEEP_FP16 = 0x80,
    IMPL_MODE_RESERVED = 0xFFFFFFFF
};
```
