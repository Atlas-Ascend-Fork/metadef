# GetOptionalInputSymbolTensor

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:34:35.620Z pushedAt=2026-12-16T06:37:25.821Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Obtains the pointer to the input symbol tensor of type `OPTIONAL_INPUT` based on the input index in the IR prototype definition of the operator.

## Prototype

```cpp
const SymbolTensor *GetOptionalInputSymbolTensor(size_t ir_index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|ir_index|Input|Input index in the operator IR prototype definition, counted from 0.|

## Return Value

Returns a read-only pointer to the input symbol tensor. Returns a null pointer when `ir_index` is invalid, the optional input is not instantiated, or no symbol information is provided for the input.

For the definition of the **SymbolTensor** type, see [SymbolTensor](../symboltensor/SymbolTensor.md).

## Constraints

The symbol value in **SymbolTensor** is available only when data dependency is set through `OpParamDef::ValueDepend` or `OpImplRegisterV2::InputsDataDependency` and a constant or upstream symbol value exists. Before reading the symbol value, use `HasValue()` and `GetValueCount()` to check whether the symbol value is valid.

## Example

```cpp
ge::graphStatus InferSymbolForXXX(gert::InferSymbolContext *context) {
    const gert::SymbolTensor *axes_tensor = context->GetOptionalInputSymbolTensor(1);
    if (axes_tensor != nullptr && axes_tensor->HasValue()) {
        // Read axes_tensor->GetValue(i) for inference.
    }
    return ge::GRAPH_SUCCESS;
}
```
