# SetDimNum

## 产品支持情况

全量芯片支持。

## 功能说明

设置SymbolShape的维度个数。

## 函数原型

```cpp
SymbolShape &SetDimNum(size_t dim_num)
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|dim_num|输入|目标维度个数。|

## 返回值说明

返回当前SymbolShape对象引用`*this`，支持链式调用。

## 约束说明

若设置的`dim_num`大于当前维数，扩展出的维度为默认构造的无效`ge::Expression`，须配合[SetDim](SetDim.md)逐维赋值后再使用。

## 调用示例

```cpp
gert::SymbolShape shape;
shape.SetDimNum(2U);
shape.SetDim(0U, ge::Symbol("s0"));
shape.SetDim(1U, ge::Symbol(16));
```
