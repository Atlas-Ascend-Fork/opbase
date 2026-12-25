# AllocFloatArray

## 功能说明

本函数是aclOpExecutor类的成员函数，用于申请一个aclFloatArray，并使用指定内存中的值对其进行初始化。

## 函数原型

```cpp
aclFloatArray *AllocFloatArray(const float *value, uint64_t size)
```

## 参数说明

| 参数 | 输入/输出 | 说明 |
| --- | --- | --- |
| value | 输入 | 源数据，用于初始化aclFloatArray。 |
| size | 输入 | 源数据的元素个数；为0时申请空数组。 |

## 返回值说明

返回申请到的aclFloatArray对象，申请失败返回nullptr。

## 约束说明

当size不为0时，入参指针不能为空。

## 调用示例

```cpp
// 申请一个长度为10的aclFloatArray
void Func(aclOpExecutor *executor) {
    constexpr uint64_t arrayLen = 10;
    float myArray[arrayLen] = {};
    aclFloatArray *array = executor->AllocFloatArray(myArray, arrayLen);
}
```
