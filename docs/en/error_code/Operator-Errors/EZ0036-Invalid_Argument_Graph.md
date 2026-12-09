# EZ0036 Invalid\_Argument\_Graph

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:57:25.313Z pushedAt=2026-12-01T08:17:17.884Z nl=2 -->

## Error Message

Below is the error message format. The placeholders %s represent the node name and the error cause in order:

```text
The input graph contains an invalid node %s. Reason: %s.
```

The following is an error example:

```text
The input graph contains an invalid node bias_1. Reason: In the fusion pass Conv2DPostCubeToExtendConv2DFusionPass, the output node connected to this node can only be of the following types: AscendDequant, AscendRequant.
```

## Solution

1. For details about the dump graph, see the official documentation.
2. Check and modify the input graph structure.
