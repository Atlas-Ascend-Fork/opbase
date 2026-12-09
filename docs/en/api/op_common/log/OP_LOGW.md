# OP\_LOGW

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:48:54.150Z pushedAt=2026-12-01T08:17:17.686Z nl=2 -->

## Function

Prints operator WARNING logs.

## Prototype

```cpp
OP_LOGW(opName, ...)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| opName | Input | Object to be printed. It can be an operator name, indicating that the operator information will be printed, or a function name, indicating that the information related to the function will be printed. The value can be either a `const char*` or a `std::string`. |
| ... | Input | Format string and its corresponding variable arguments, in the same format as printf, i.e., all arguments of the prototype except opName, for example, "%ld and %ld cannot broadcast!", dim1, dim2. |

## Return Values

None

## Constraints

None

## Examples

The following code is for reference only and should not be copied directly for execution:

```cpp
bool BroadcastDim(int64_t& dim1, const int64_t dim2)
{
    if ((dim1 != 1) && (dim2 != 1)) {
        OP_LOGW("BroadcastDim", "%ld and %ld cannot broadcast!", dim1, dim2);
        return false;
    }

    return true;
}
```
