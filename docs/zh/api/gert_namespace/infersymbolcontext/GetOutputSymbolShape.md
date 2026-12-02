# GetOutputSymbolShape

## 产品支持情况

全量芯片支持。

## 功能说明

根据算子输出索引获取对应的输出符号Shape指针，用于写入符号Shape推导结果。这里的输出索引是指算子实例化后实际的索引，不是原型定义中的索引。

## 函数原型

```cpp
SymbolShape *GetOutputSymbolShape(size_t index)
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|index|输入|算子实例化后的实际输出索引，从0开始计数。|

## 返回值说明

返回可写的输出符号Shape指针；当`index`无效时，返回空指针。

关于SymbolShape类型的定义，请参见[SymbolShape](../symbolshape/SymbolShape.md)。

## 约束说明

无

## 调用示例

```cpp
ge::graphStatus InferSymbolForElemwise(gert::InferSymbolContext *context) {
    const gert::SymbolShape *in_shape = context->GetInputSymbolShape(0);
    if (in_shape == nullptr) {
        return ge::GRAPH_NOT_CHANGED;
    }
    gert::SymbolShape *out_shape = context->GetOutputSymbolShape(0);
    if (out_shape == nullptr) {
        return ge::GRAPH_FAILED;
    }
    out_shape->SetDimNum(in_shape->GetDimNum());
    for (size_t i = 0U; i < in_shape->GetDimNum(); ++i) {
        out_shape->SetDim(i, in_shape->GetDim(i));
    }
    return ge::GRAPH_SUCCESS;
}
```
