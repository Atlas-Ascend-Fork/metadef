# GetOptionalInputSymbolShape

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:33:58.297Z pushedAt=2026-12-16T06:37:25.820Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Obtains the input symbol shape pointer of type `OPTIONAL_INPUT` according to the input index in the operator IR prototype definition.

## Prototype

```cpp
const SymbolShape *GetOptionalInputSymbolShape(size_t ir_index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|ir_index|Input|Input index in the operator IR prototype definition, counted from 0.|

## Return Value

Returns a read-only input symbol shape pointer. A null pointer is returned when `ir_index` is invalid, the optional input is not instantiated, or no symbol information is provided for the input.

For the definition of the **SymbolShape** type, see [SymbolShape](../symbolshape/SymbolShape.md).

## Constraints

None

## Example

```cpp
ge::graphStatus InferSymbolForXXX(gert::InferSymbolContext *context) {
    const gert::SymbolShape *opt_shape = context->GetOptionalInputSymbolShape(2);
    if (opt_shape != nullptr) {
        // Perform inference based on the symbol shape of the optional input.
    }
    return ge::GRAPH_SUCCESS;
}
```
