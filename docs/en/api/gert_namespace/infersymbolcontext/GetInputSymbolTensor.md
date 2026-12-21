# GetInputSymbolTensor

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:33:05.093Z pushedAt=2026-12-16T06:37:25.819Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Obtains the corresponding input symbol tensor pointer based on the operator input index. The input index here refers to the actual index after the operator is instantiated, not the index in the prototype definition.

## Prototype

```cpp
const SymbolTensor *GetInputSymbolTensor(size_t index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Actual input index after operator instantiation, counted from 0.|

## Return Value

Returns a read-only input symbol tensor pointer. When `index` is invalid, or the input has not provided symbol information yet, a null pointer is returned.

For the definition of the **SymbolTensor** type, see [SymbolTensor](../symboltensor/SymbolTensor.md).

## Constraints

The symbol values in **SymbolTensor** are available only when data dependency is set via `OpParamDef::ValueDepend` or `OpImplRegisterV2::InputsDataDependency` and constants or upstream symbol values exist. Before reading symbol values, call `HasValue()` and `GetValueCount()` to check whether the symbol values are valid.

## Example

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
    // Derive the output symbol shape via shape_tensor->GetValueCount() and shape_tensor->GetValue(i).
    return ge::GRAPH_SUCCESS;
}
```
