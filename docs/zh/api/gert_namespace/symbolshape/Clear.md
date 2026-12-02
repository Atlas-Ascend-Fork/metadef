# Clear

## 产品支持情况

全量芯片支持。

## 功能说明

清空SymbolShape中的所有维度，将维数归零。

## 函数原型

```cpp
void Clear()
```

## 参数说明

无

## 返回值说明

无

## 约束说明

无

## 调用示例

```cpp
gert::SymbolShape shape({ge::Symbol(3), ge::Symbol(256)});
shape.Clear(); // GetDimNum() == 0
```
