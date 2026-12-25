# CanCast

## 功能说明

判断源数据类型是否可以cast到目的数据类型。

## 函数原型

```cpp
bool CanCast(const ge::DataType from, const ge::DataType to)
```

## 参数说明

| 参数 | 输入/输出 | 说明 |
| --- | --- | --- |
| from | 输入 | 源数据类型。 |
| to | 输入 | 目的数据类型。 |

## 返回值说明

该接口只判断类型转换规则，不执行数据转换。以下情况返回false，其他情况返回true。

- 从复数类型转为非复数类型。
- 从浮点类型转为整数类型。
- 从非布尔类型转为布尔类型。

例如，`DT_INT32`转为`DT_INT8`时返回true，但这不保证源数值在目的数据类型的表示范围内。

## 约束说明

无

## 调用示例

```cpp
// 校验dtype是否可以转为int8类型，不可以则提前返回
void Func(const ge::DataType dtype) {
    if (!CanCast(dtype, op::DataType::DT_INT8)) {
        return;
    }
    // 后续执行算子计算逻辑
}
```
