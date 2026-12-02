# GetDim

## 产品支持情况

全量芯片支持。

## 功能说明

获取第`idx`维的只读符号表达式引用。

## 函数原型

```cpp
const ge::Expression &GetDim(size_t idx) const
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|idx|输入|维度索引，从0开始计数。|

## 返回值说明

返回第`idx`维的只读`ge::Expression`引用。

## 约束说明

调用方须保证`idx < GetDimNum()`，越界访问属于未定义行为。

## 调用示例

```cpp
gert::SymbolShape shape({ge::Symbol("s0"), ge::Symbol(16)});
const ge::Expression &dim0 = shape.GetDim(0U);
```
