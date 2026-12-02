# SetValueCount

## 产品支持情况

全量芯片支持。

## 功能说明

设置SymbolTensor的符号值个数；若此前无符号值，会初始化符号值存储空间，使`HasValue()`变为`true`。

## 函数原型

```cpp
SymbolTensor &SetValueCount(size_t value_count)
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|value_count|输入|符号值个数。|

## 返回值说明

返回当前SymbolTensor对象引用`*this`，支持链式调用。

## 约束说明

若设置的`value_count`大于当前值，扩展出的元素为默认构造的无效`ge::Expression`，须配合[SetValue](SetValue.md)逐一赋值后使用。

## 调用示例

```cpp
out_tensor->SetValueCount(2U);
out_tensor->SetValue(0U, ge::Symbol("s0")).SetValue(1U, ge::Symbol(16));
```
