# GetOriginSymbolShape

## 产品支持情况

全量芯片支持。

## 功能说明

获取只读的原始格式符号Shape引用。

## 函数原型

```cpp
const SymbolShape &GetOriginSymbolShape() const
```

## 参数说明

无

## 返回值说明

返回只读的[SymbolShape](../symbolshape/SymbolShape.md)引用。

## 约束说明

无

## 调用示例

```cpp
const gert::SymbolShape &origin_shape = tensor.GetOriginSymbolShape();
size_t rank = origin_shape.GetDimNum();
```
