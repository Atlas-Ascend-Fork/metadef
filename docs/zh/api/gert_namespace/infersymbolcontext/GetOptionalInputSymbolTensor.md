# GetOptionalInputSymbolTensor

## 产品支持情况

全量芯片支持。

## 功能说明

根据算子IR原型定义中的输入索引，获取`OPTIONAL_INPUT`类型的输入符号Tensor指针。

## 函数原型

```cpp
const SymbolTensor *GetOptionalInputSymbolTensor(size_t ir_index) const
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|ir_index|输入|算子IR原型定义中的输入索引，从0开始计数。|

## 返回值说明

返回只读的输入符号Tensor指针；当`ir_index`无效、该可选输入未实例化，或该输入尚未提供符号信息时，返回空指针。

关于SymbolTensor类型的定义，请参见[SymbolTensor](../symboltensor/SymbolTensor.md)。

## 约束说明

仅在通过`OpParamDef::ValueDepend`或`OpImplRegisterV2::InputsDataDependency`设置数据依赖、且存在常量或上游符号值时，SymbolTensor中的符号值才可用。读取符号值前，应先通过`HasValue()`和`GetValueCount()`判断符号值是否有效。

## 调用示例

```cpp
ge::graphStatus InferSymbolForXXX(gert::InferSymbolContext *context) {
    const gert::SymbolTensor *axes_tensor = context->GetOptionalInputSymbolTensor(1);
    if (axes_tensor != nullptr && axes_tensor->HasValue()) {
        // 读取axes_tensor->GetValue(i)参与推导
    }
    return ge::GRAPH_SUCCESS;
}
```
