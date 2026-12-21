# GetRequiredInputSymbolShape

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:36:10.141Z pushedAt=2026-12-16T06:37:25.823Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Obtains the input symbol shape pointer of the `REQUIRED_INPUT` type based on the input index in the operator IR prototype definition.

## Prototype

```cpp
const SymbolShape *GetRequiredInputSymbolShape(size_t ir_index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|ir_index|Input|Input index in the operator IR prototype definition, counted from 0.|

## Return Value

Returns a read-only input symbol shape pointer. A null pointer is returned when `ir_index` is invalid, the input is not instantiated, or the input has not provided symbol information.

For the definition of the **SymbolShape** type, see [SymbolShape](../symbolshape/SymbolShape.md).

## Constraints

None

## Example

```cpp
ge::graphStatus InferSymbolForXXX(gert::InferSymbolContext *context) {
    const gert::SymbolShape *x_shape = context->GetRequiredInputSymbolShape(0);
    if (x_shape == nullptr) {
        return ge::GRAPH_NOT_CHANGED;
    }
    // Derive the output symbol shape using x_shape.
    return ge::GRAPH_SUCCESS;
}
```
