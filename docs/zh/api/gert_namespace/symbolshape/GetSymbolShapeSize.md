# GetSymbolShapeSize

## 产品支持情况

全量芯片支持。

## 功能说明

计算SymbolShape各维度表达式的连乘积，即元素总个数的符号表达式。维数为0的标量场景返回`ge::Symbol(1)`；若存在任意维度为无效表达式，则返回`ge::Symbol(0)`。

## 函数原型

```cpp
const ge::Expression &GetSymbolShapeSize() const
```

## 参数说明

无

## 返回值说明

返回只读的`ge::Expression`引用，表示当前符号Shape的总元素个数表达式。

## 约束说明

内部对计算结果做缓存；当调用`Clear`、`AppendDim`、`SetDimNum`或`SetDim`修改维度时缓存自动失效。

## 调用示例

```cpp
ge::Symbol s0("s0");
gert::SymbolShape shape({s0, ge::Symbol(16)});
const ge::Expression &elem_num = shape.GetSymbolShapeSize(); // s0 * 16
```
