# SetOriginSymbolShape

## 产品支持情况

全量芯片支持。

## 功能说明

设置SymbolTensor的原始格式符号Shape。

## 函数原型

```cpp
void SetOriginSymbolShape(const SymbolShape &ori_symbol_shape)
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|ori_symbol_shape|输入|要设置的原始格式符号Shape，参见[SymbolShape](../symbolshape/SymbolShape.md)。|

## 返回值说明

无

## 约束说明

无

## 调用示例

```cpp
gert::SymbolShape out_shape({ge::Symbol("s0"), ge::Symbol(16)});
out_tensor->SetOriginSymbolShape(out_shape);
```
