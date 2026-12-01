# GetInputSymbolTensor

## 产品支持情况

全量芯片支持。

## 功能说明

根据算子输入索引获取对应的输入符号Tensor指针。这里的输入索引是指算子实例化后实际的索引，不是原型定义中的索引。

## 函数原型

```cpp
const SymbolTensor *GetInputSymbolTensor(size_t index) const
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|index|输入|算子实例化后的实际输入索引，从0开始计数。|

## 返回值说明

返回只读的输入符号Tensor指针；当`index`无效，或该输入尚未提供符号信息时，返回空指针。

关于SymbolTensor类型的定义，请参见[SymbolTensor](../symboltensor/SymbolTensor.md)。

## 约束说明

仅在通过`OpParamDef::ValueDepend`或`OpImplRegisterV2::InputsDataDependency`设置数据依赖、且存在常量或上游符号值时，SymbolTensor中的符号值才可用。读取符号值前，应先通过`HasValue()`和`GetValueCount()`判断符号值是否有效。

## 调用示例

```cpp
ge::graphStatus InferSymbolForReshape(gert::InferSymbolContext *context) {
    const gert::SymbolShape *x_shape = context->GetInputSymbolShape(0);
    const gert::SymbolTensor *shape_tensor = context->GetInputSymbolTensor(1);
    gert::SymbolShape *y_shape = context->GetOutputSymbolShape(0);
    if (x_shape == nullptr || shape_tensor == nullptr || !shape_tensor->HasValue()) {
        return ge::GRAPH_NOT_CHANGED;
    }
    if (y_shape == nullptr) {
        return ge::GRAPH_FAILED;
    }
    // 通过shape_tensor->GetValueCount()与shape_tensor->GetValue(i)推导输出符号Shape
    return ge::GRAPH_SUCCESS;
}
```
