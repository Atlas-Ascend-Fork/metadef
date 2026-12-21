# GetOutputSymbolTensor

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:36:07.938Z pushedAt=2026-12-16T06:37:25.822Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Obtains the pointer to the output **SymbolTensor** corresponding to an operator output index, for writing both the output symbol shape and the symbol tensor value. The output index here refers to the actual index after operator instantiation, not the index in the prototype definition.

## Prototype

```cpp
SymbolTensor *GetOutputSymbolTensor(size_t index)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Actual output index after operator instantiation, counted from 0.|

## Return Value

Returns a writable pointer to the output **SymbolTensor**; returns a null pointer when `index` is invalid.

For the definition of the **SymbolTensor** type, see [SymbolTensor](../symboltensor/SymbolTensor.md).

## Constraints

None

## Example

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
