# GetOutputSymbolShape

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:34:45.946Z pushedAt=2026-12-16T06:37:25.822Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Obtains the corresponding output symbol shape pointer based on the operator output index, which is used to write the symbol shape inference result. The output index here refers to the actual index after operator instantiation, not the index in the prototype definition.

## Prototype

```cpp
SymbolShape *GetOutputSymbolShape(size_t index)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Actual output index after operator instantiation, counted from 0.|

## Return Value

Returns a writable output symbol shape pointer; returns a null pointer when `index` is invalid.

For the definition of the **SymbolShape** type, see [SymbolShape](../symbolshape/SymbolShape.md).

## Constraints

None

## Example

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
