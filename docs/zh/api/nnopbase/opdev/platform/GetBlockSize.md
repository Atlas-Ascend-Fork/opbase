# GetBlockSize

## 功能说明

获取当前NPU平台上一个DataBlock的大小（单位Byte）。DataBlock是Vector计算单元访问Unified Buffer（UB）的最小数据块，UB中的数据需按DataBlock对齐。

## 函数原型

```cpp
int64_t GetBlockSize() const;
```

## 参数说明

无

## 返回值说明

返回`int64_t`。

## 约束说明

无

## 调用示例

```cpp
// 获取当前NPU平台上一个DataBlock所占的大小
void func() {
    int64_t size = GetCurrentPlatformInfo().GetBlockSize();
}
```
