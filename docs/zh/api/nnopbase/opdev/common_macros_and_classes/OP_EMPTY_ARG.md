# OP\_EMPTY\_ARG

## 宏功能

用于表示一个空的参数。

## 宏原型

```cpp
OP_EMPTY_ARG
```

## 参数说明

无

## 约束说明

无

## 调用示例

```cpp
// 作为INFER_SHAPE的属性参数占位，表示算子无属性
auto ret = INFER_SHAPE(ArgMaxV2, OP_INPUT(x, dimTensor), OP_OUTPUT(out), OP_EMPTY_ARG);
```
