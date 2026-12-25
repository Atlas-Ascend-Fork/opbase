# GetViewStrides

## 功能说明

获取aclTensor的ViewStrides。

## 函数原型

```cpp
const op::Strides& GetViewStrides() const
```

## 参数说明

无

## 返回值说明

返回const op::Strides&，引用Tensor持有的view strides。由于返回引用不会延长Tensor的生命周期，因此若需长期持有该数据，应参照调用示例将其按值复制为独立对象。

## 约束说明

无

## 调用示例

```cpp
// 获取input的ViewStrides并依次打印出每一维的stride大小
void Func(const aclTensor *input) {
    auto strides = input->GetViewStrides();
    for (int64_t stride : strides) {
        std::cout << stride << std::endl;
    }
}
```
