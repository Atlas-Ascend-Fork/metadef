# SetDim

## 产品支持情况

全量芯片支持。

## 功能说明

设置第`idx`维的符号表达式。

## 函数原型

```cpp
SymbolShape &SetDim(size_t idx, const ge::Expression &dim_value)
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|idx|输入|维度索引，从0开始计数。|
|dim_value|输入|待写入的维度符号表达式。|

## 返回值说明

返回当前SymbolShape对象引用`*this`，支持链式调用。

## 约束说明

调用方须保证`idx < GetDimNum()`，越界访问属于未定义行为。

## 调用示例

```cpp
gert::SymbolShape shape({ge::Symbol("s0"), ge::Symbol(16)});
shape.SetDim(1U, ge::Symbol(32));
```
