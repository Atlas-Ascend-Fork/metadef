# GetInputSymbolShape

## 产品支持情况

全量芯片支持。

## 功能说明

根据算子输入索引获取对应的输入符号Shape指针。这里的输入索引是指算子实例化后实际的索引，不是原型定义中的索引。

## 函数原型

```cpp
const SymbolShape *GetInputSymbolShape(size_t index) const
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|index|输入|算子实例化后的实际输入索引，从0开始计数。|

## 返回值说明

返回只读的输入符号Shape指针；当`index`无效，或该输入尚未提供符号信息时，返回空指针。

关于SymbolShape类型的定义，请参见[SymbolShape](../symbolshape/SymbolShape.md)。

## 约束说明

无

## 调用示例

```cpp
ge::graphStatus InferSymbolForAdd(gert::InferSymbolContext *context) {
    const gert::SymbolShape *x_shape = context->GetInputSymbolShape(0);
    gert::SymbolShape *y_shape = context->GetOutputSymbolShape(0);
    if (x_shape == nullptr) {
        return ge::GRAPH_NOT_CHANGED;
    }
    if (y_shape == nullptr) {
        return ge::GRAPH_FAILED;
    }
    *y_shape = *x_shape;
    return ge::GRAPH_SUCCESS;
}
```
