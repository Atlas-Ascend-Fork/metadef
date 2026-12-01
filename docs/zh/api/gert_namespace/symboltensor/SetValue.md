# SetValue

## 产品支持情况

全量芯片支持。

## 功能说明

设置第`idx`个位置的符号值。

## 函数原型

```cpp
SymbolTensor &SetValue(size_t idx, const ge::Expression &value)
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|idx|输入|符号值索引，从0开始计数。|
|value|输入|待写入的符号值表达式。|

## 返回值说明

返回当前SymbolTensor对象引用`*this`，支持链式调用。

## 约束说明

调用前须先通过[SetValueCount](SetValueCount.md)或带符号值的构造函数初始化符号值空间，并保证`idx < GetValueCount()`；若尚未初始化符号值空间，调用不执行写入。

## 调用示例

```cpp
out_tensor->SetValueCount(1U);
out_tensor->SetValue(0U, ge::Symbol(4));
```
