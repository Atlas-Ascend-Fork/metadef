# GetRequiredInputSymbolTensor

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:36:59.025Z pushedAt=2026-12-16T06:37:25.827Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Obtains the pointer to the input symbol tensor of the `REQUIRED_INPUT` type based on the input index in the operator IR prototype definition.

## Prototype

```cpp
const SymbolTensor *GetRequiredInputSymbolTensor(size_t ir_index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|ir_index|Input|Input index in the operator IR prototype definition, counted from 0.|

## Return Value

Returns a read-only pointer to the input symbol tensor. Returns a null pointer when `ir_index` is invalid or when no symbol information has been provided for the input.

For the definition of the **SymbolTensor** type, see [SymbolTensor](../symboltensor/SymbolTensor.md).

## Constraints

The symbol values in **SymbolTensor** are available only when data dependency is set through `OpParamDef::ValueDepend` or `OpImplRegisterV2::InputsDataDependency` and constants or upstream symbol values exist. Before reading a symbol value, call `HasValue()` and `GetValueCount()` to check whether the symbol value is valid.

## Example

```cpp
ge::graphStatus InferSymbolForXXX(gert::InferSymbolContext *context) {
    const gert::SymbolTensor *in_tensor = context->GetRequiredInputSymbolTensor(1);
    if (in_tensor == nullptr || !in_tensor->HasValue()) {
        return ge::GRAPH_NOT_CHANGED;
    }
    // Read in_tensor->GetValue(i).
    return ge::GRAPH_SUCCESS;
}
```
