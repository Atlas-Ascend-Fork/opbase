# GetBlockSize

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:40:32.929Z pushedAt=2026-12-01T08:17:17.483Z nl=2 -->

## Function

Obtains the size (in bytes) of a DataBlock on the current NPU platform. A DataBlock is the smallest data block that the Vector computation unit accesses on the Unified Buffer (UB), and data in the UB must be aligned to DataBlocks.

## Prototype

```cpp
int64_t GetBlockSize() const;
```

## Parameters

None

## Return Values

Returns `int64_t`.

## Constraints

None

## Examples

```cpp
// Obtain the size of a DataBlock on the current NPU platform.
void func() {
    int64_t size = GetCurrentPlatformInfo().GetBlockSize();
}
```
