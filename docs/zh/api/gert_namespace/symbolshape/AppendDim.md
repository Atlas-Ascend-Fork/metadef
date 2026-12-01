# AppendDim

## 产品支持情况

全量芯片支持。

## 功能说明

在SymbolShape末尾追加一个维度符号表达式。

## 函数原型

```cpp
SymbolShape &AppendDim(const ge::Expression &dim_value)
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|dim_value|输入|要追加的维度符号表达式。|

## 返回值说明

返回当前SymbolShape对象引用`*this`，支持链式调用。

## 约束说明

无

## 调用示例

```cpp
gert::SymbolShape shape;
shape.AppendDim(ge::Symbol("s0")).AppendDim(ge::Symbol(16));
```
