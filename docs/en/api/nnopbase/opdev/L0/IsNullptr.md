# IsNullptr

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:35:16.697Z pushedAt=2026-12-01T08:17:17.375Z nl=2 -->

## Applicable Products

<!-- npu="950" id1 -->
- Ascend 950PR&950DT products: Not supported
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3 products: Supported
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2 products: Supported
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2 inference products: Not supported
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas inference products: Supported
<!-- end id5 -->
<!-- npu="910" id6 -->
- Atlas training products: Supported
<!-- end id6 -->

## Function

Determines whether the input pointer is null. If yes, returns `true` and prints an error log. Otherwise, returns `false`.

## Prototype

```cpp
static inline bool IsNullptr(const aclTensor *tensor, const char *name)
```

```cpp
static inline bool IsNullptr(const aclTensorList *tensorList, const char *name)
```

```cpp
static inline bool IsNullptr(const aclScalar *scalar, const char *name)
```

```cpp
static inline bool IsNullptr(const aclIntArray *intArr, const char *name)
```

```cpp
static inline bool IsNullptr(const aclBoolArray *boolArr, const char *name)
```

```cpp
static inline bool IsNullptr(const aclFloatArray *floatArr, const char *name)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| tensor | Input | The pointer to be checked. Supports the aclTensor \*, aclTensorList \*, aclScalar \*, aclIntArray \*, aclBoolArray \*, and aclFloatArray \* types. |
| name | Input | An identifier of the pointer to be checked. If the checked pointer is null, this identifier (name) is output in the printed error log. |

## Return Values

Returns a bool type. If the pointer is determined null, returns `true`. Otherwise, returns `false`.

## Constraints

None

## Examples

```cpp
#define OP_CHECK_NULL(param, retExpr) \
  if (IsNullptr(param, #param)) { \
    retExpr; \
  }
```
