# OP\_LOGE\_FOR\_INVALID\_GRAPH\_NODE

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:46:05.206Z pushedAt=2026-12-01T08:17:17.607Z nl=2 -->

## Function

Records and reports an invalid graph node error. When the input graph contains an invalid node, an ERROR-level log is output and the EZ0036 error code is reported.

## Prototype

```cpp
OP_LOGE_FOR_INVALID_GRAPH_NODE(nodeName, reason)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| nodeName | Input | Name of the graph node. Supported types: const char* and std::string. |
| reason | Input | Error reason. Supported types: const char* and std::string. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
if (nodeType == nullptr) {
    OP_LOGE_FOR_INVALID_GRAPH_NODE(nodeName, "node type is null");
    return ge::GRAPH_FAILED;
}
```
