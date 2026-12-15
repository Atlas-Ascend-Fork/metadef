# SetDim

## 函数功能

向指定轴的位置写入维度值。Shape的维数由`SetDimNum`和`AppendDim`管理。

## 函数原型

```cpp
void SetDim(size_t idx, const int64_t dim_value)
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|idx|输入|从0开始的轴索引，有效索引小于`kMaxDimNum`。|
|dim_value|输入|对idx轴设置的维度值。|

## 返回值说明

无。

## 约束说明

写入当前维数之外的位置后，调用`SetDimNum`将该轴纳入Shape。也可以调用`AppendDim`写入下一轴的维度值并增加维数。

## 调用示例

```cpp
gert::Shape shape({2});
shape.SetDim(1U, 3);
auto rank_before = shape.GetDimNum(); // 1
shape.SetDimNum(2U);
auto size = shape.GetShapeSize(); // 6
```
