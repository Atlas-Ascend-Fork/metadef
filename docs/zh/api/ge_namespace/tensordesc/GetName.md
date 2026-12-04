# GetName

## 函数功能

获取TensorDesc所描述Tensor的名称。

## 函数原型

> [!NOTE]说明
> 数据类型为string的接口后续版本会废弃，建议使用数据类型为非string的接口。

```cpp
std::string GetName() const
graphStatus GetName(AscendString &name)
graphStatus GetName(AscendString &name) const
```

## 参数说明

|参数名|输入/输出|描述|
|--|--|--|
|name|输出|算子名称。|

## 返回值

`std::string GetName() const`返回TensorDesc所描述Tensor的名称。

`graphStatus GetName(AscendString &name)`和
`graphStatus GetName(AscendString &name) const`：获取name成功，返回
GRAPH\_SUCCESS，否则返回GRAPH\_FAILED。

## 异常处理

无。

## 约束说明

无。
