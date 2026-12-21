# GetInputSymbolShape

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:33:05.885Z pushedAt=2026-12-16T06:37:25.820Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Obtains the pointer to the input symbol shape based on the operator input index. The input index here refers to the actual index after operator instantiation, not the index in the prototype definition.

## Prototype

```cpp
const SymbolShape *GetInputSymbolShape(size_t index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Actual input index after operator instantiation, counted from 0.|

## Return Value

Returns a read-only pointer to the input symbol shape; returns a null pointer when `index` is invalid or no symbol information has been provided for this input.

For the definition of the **SymbolShape** type, see [SymbolShape](../symbolshape/SymbolShape.md).

## Constraints

None

## Example

```cpp
ge::graphStatus InferSymbolForAdd(gert::InferSymbolContext *context) {
    const gert::SymbolShape *x_shape = context->GetInputSymbolShape(0);
    gert::SymbolShape *y_shape = context->GetOutputSymbolShape(0);
    if (x_shape == nullptr) {
        return ge::GRAPH_NOT_CHANGED;
    }
    if (y_shape == nullptr) {
        return ge::GRAPH_FAILED;
    }
    *y_shape = *x_shape;
    return ge::GRAPH_SUCCESS;
}
```
