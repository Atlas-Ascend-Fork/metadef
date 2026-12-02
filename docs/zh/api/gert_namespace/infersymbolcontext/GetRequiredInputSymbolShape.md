# GetRequiredInputSymbolShape

## 产品支持情况

全量芯片支持。

## 功能说明

根据算子IR原型定义中的输入索引，获取`REQUIRED_INPUT`类型的输入符号Shape指针。

## 函数原型

```cpp
const SymbolShape *GetRequiredInputSymbolShape(size_t ir_index) const
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|ir_index|输入|算子IR原型定义中的输入索引，从0开始计数。|

## 返回值说明

返回只读的输入符号Shape指针；当`ir_index`无效、该输入未实例化，或该输入尚未提供符号信息时，返回空指针。

关于SymbolShape类型的定义，请参见[SymbolShape](../symbolshape/SymbolShape.md)。

## 约束说明

无

## 调用示例

```cpp
ge::graphStatus InferSymbolForXXX(gert::InferSymbolContext *context) {
    const gert::SymbolShape *x_shape = context->GetRequiredInputSymbolShape(0);
    if (x_shape == nullptr) {
        return ge::GRAPH_NOT_CHANGED;
    }
    // 使用x_shape推导输出符号Shape
    return ge::GRAPH_SUCCESS;
}
```
