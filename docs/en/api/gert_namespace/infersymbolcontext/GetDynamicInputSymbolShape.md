# GetDynamicInputSymbolShape

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:32:33.017Z pushedAt=2026-12-16T06:37:25.817Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Obtains the input symbol shape pointer of the `DYNAMIC_INPUT` type based on the input index in the operator IR prototype definition and the instance relative index.

## Prototype

```cpp
const SymbolShape *GetDynamicInputSymbolShape(size_t ir_index, const size_t relative_index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|ir_index|Input|Input index in the operator IR prototype definition, counted from 0.|
|relative_index|Input|Relative index of the instantiated dynamic input, starting from 0. For example, if a `DYNAMIC_INPUT` is instantiated into three inputs, the valid range of `relative_index` is [0, 2].|

## Return Value

Returns a read-only input symbol shape pointer; returns a null pointer when `ir_index` or `relative_index` is invalid, or when symbol information has not been provided for the input.

For the definition of the **SymbolShape** type, see [SymbolShape](../symbolshape/SymbolShape.md).

## Constraints

None

## Example

```cpp
ge::graphStatus InferSymbolForConcat(gert::InferSymbolContext *context) {
    const gert::SymbolShape *in0 = context->GetDynamicInputSymbolShape(0, 0);
    const gert::SymbolShape *in1 = context->GetDynamicInputSymbolShape(0, 1);
    if (in0 == nullptr || in1 == nullptr) {
        return ge::GRAPH_NOT_CHANGED;
    }
    // Derive the output symbol Shape using in0 and in1.
    return ge::GRAPH_SUCCESS;
}
```
