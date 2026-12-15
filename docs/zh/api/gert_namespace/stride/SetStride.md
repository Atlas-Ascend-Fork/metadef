# SetStride

## 函数功能

向指定轴的位置写入步长值。Stride的维数由`SetDimNum`和`AppendStride`管理。

## 函数原型

```cpp
void SetStride(size_t idx, const int64_t stride)
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|idx|输入|从0开始的轴索引，有效索引小于`kMaxDimNum`。|
|stride|输入|对idx轴设置的步长。|

## 返回值说明

无。

## 约束说明

写入当前维数之外的位置后，调用`SetDimNum`将该轴纳入Stride。也可以调用`AppendStride`写入下一轴的步长值并增加维数。

## 调用示例

```cpp
gert::Stride stride({32});
stride.SetStride(1U, 1);
auto rank_before = stride.GetDimNum(); // 1
stride.SetDimNum(2U);
auto rank_after = stride.GetDimNum(); // 2
```
