# GetDynamicInputSymbolTensor

## 产品支持情况

全量芯片支持。

## 功能说明

根据算子IR原型定义中的输入索引与实例相对索引，获取`DYNAMIC_INPUT`类型的输入符号Tensor指针。

## 函数原型

```cpp
const SymbolTensor *GetDynamicInputSymbolTensor(size_t ir_index, const size_t relative_index) const
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|ir_index|输入|算子IR原型定义中的输入索引，从0开始计数。|
|relative_index|输入|该动态输入实例化后的相对索引，从0开始计数。例如某个`DYNAMIC_INPUT`实例化了3个输入，则`relative_index`的有效范围是[0, 2]。|

## 返回值说明

返回只读的输入符号Tensor指针；当`ir_index`或`relative_index`无效，或该输入尚未提供符号信息时，返回空指针。

关于SymbolTensor类型的定义，请参见[SymbolTensor](../symboltensor/SymbolTensor.md)。

## 约束说明

仅在通过`OpParamDef::ValueDepend`或`OpImplRegisterV2::InputsDataDependency`设置数据依赖、且存在常量或上游符号值时，SymbolTensor中的符号值才可用。读取符号值前，应先通过`HasValue()`和`GetValueCount()`判断符号值是否有效。

## 调用示例

```cpp
ge::graphStatus InferSymbolForPack(gert::InferSymbolContext *context) {
    const gert::SymbolTensor *in0 = context->GetDynamicInputSymbolTensor(0, 0);
    const gert::SymbolTensor *in1 = context->GetDynamicInputSymbolTensor(0, 1);
    if (in0 == nullptr || in1 == nullptr || !in0->HasValue() || !in1->HasValue()) {
        return ge::GRAPH_NOT_CHANGED;
    }
    // 使用动态输入的符号值推导输出
    return ge::GRAPH_SUCCESS;
}
```
