# GetDynamicInputSymbolTensor

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:33:03.794Z pushedAt=2026-12-16T06:37:25.818Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Obtains the input symbol tensor pointer of type `DYNAMIC_INPUT` based on the input index in the operator IR prototype definition and the instance relative index.

## Prototype

```cpp
const SymbolTensor *GetDynamicInputSymbolTensor(size_t ir_index, const size_t relative_index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|ir_index|Input|Input index in the operator IR prototype definition, counted from 0.|
|relative_index|Input|Relative index of the instantiated dynamic input, counted from 0. For example, if a `DYNAMIC_INPUT` is instantiated into three inputs, the valid range of `relative_index` is [0, 2].|

## Return Value

Returns a read-only input symbol tensor pointer. Returns a null pointer when `ir_index` or `relative_index` is invalid, or when no symbol information is provided for the input.

For the definition of the **SymbolTensor** type, see [SymbolTensor](../symboltensor/SymbolTensor.md).

## Constraints

The symbol value in SymbolTensor is available only when data dependency is set through `OpParamDef::ValueDepend` or `OpImplRegisterV2::InputsDataDependency` and a constant or upstream symbol value exists. Before reading the symbol value, call `HasValue()` and `GetValueCount()` to determine whether the symbol value is valid.

## Example

```cpp
ge::graphStatus InferSymbolForPack(gert::InferSymbolContext *context) {
    const gert::SymbolTensor *in0 = context->GetDynamicInputSymbolTensor(0, 0);
    const gert::SymbolTensor *in1 = context->GetDynamicInputSymbolTensor(0, 1);
    if (in0 == nullptr || in1 == nullptr || !in0->HasValue() || !in1->HasValue()) {
        return ge::GRAPH_NOT_CHANGED;
    }
    // Derive the output using the symbol value of the dynamic input.
    return ge::GRAPH_SUCCESS;
}
```
