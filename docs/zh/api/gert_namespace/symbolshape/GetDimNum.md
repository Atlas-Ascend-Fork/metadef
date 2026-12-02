# GetDimNum

## 产品支持情况

全量芯片支持。

## 功能说明

获取SymbolShape的维度个数。

## 函数原型

```cpp
size_t GetDimNum() const
```

## 参数说明

无

## 返回值说明

返回维度个数，类型为`size_t`；维数为0时表示标量。

## 约束说明

无

## 调用示例

```cpp
gert::SymbolShape shape({ge::Symbol("s0"), ge::Symbol(16)});
size_t rank = shape.GetDimNum(); // 2
```
