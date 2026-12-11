# GetWorkspaceSize

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:51:06.353Z pushedAt=2026-12-01T08:17:17.743Z nl=2 -->

## Function

Gets the size of the platform LibApi Workspace, in bytes.

## Prototype

```cpp
template <typename T>
uint32_t GetWorkspaceSize(const T *context)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| context | Input | Tiling context, which is of type `TilingContext` or `TilingParseContext`. |

## Return Values

uint32\_t: Returns the size of the platform LibApi Workspace. A return value of 0 indicates that the retrieval failed.

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
compileInfo->workspaceSize = GetWorkspaceSize(context_);
```
