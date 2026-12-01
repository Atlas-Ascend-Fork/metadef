# GetOutputSymbolTensor

## 产品支持情况

全量芯片支持。

## 功能说明

根据算子输出索引获取对应的输出符号Tensor指针，用于同时写入输出符号Shape和符号Tensor值。这里的输出索引是指算子实例化后实际的索引，不是原型定义中的索引。

## 函数原型

```cpp
SymbolTensor *GetOutputSymbolTensor(size_t index)
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|index|输入|算子实例化后的实际输出索引，从0开始计数。|

## 返回值说明

返回可写的输出符号Tensor指针；当`index`无效时，返回空指针。

关于SymbolTensor类型的定义，请参见[SymbolTensor](../symboltensor/SymbolTensor.md)。

## 约束说明

无

## 调用示例

```cpp
ge::graphStatus InferSymbolForShapeOp(gert::InferSymbolContext *context) {
    const gert::SymbolShape *in_shape = context->GetInputSymbolShape(0);
    if (in_shape == nullptr) {
        return ge::GRAPH_NOT_CHANGED;
    }
    gert::SymbolTensor *out_tensor = context->GetOutputSymbolTensor(0);
    if (out_tensor == nullptr) {
        return ge::GRAPH_FAILED;
    }
    const size_t rank = in_shape->GetDimNum();
    out_tensor->SetOriginSymbolShape(gert::SymbolShape({ge::Symbol(static_cast<int64_t>(rank))}));
    out_tensor->SetValueCount(rank);
    for (size_t i = 0U; i < rank; ++i) {
        out_tensor->SetValue(i, in_shape->GetDim(i));
    }
    return ge::GRAPH_SUCCESS;
}
```
