# GetSymbolShapeSize

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:47:41.548Z pushedAt=2026-12-16T06:37:25.852Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Calculates the product of the dimension expressions of **SymbolShape**, that is, the symbol expression of the total number of elements. For a scalar scenario with zero dimensions, returns `ge::Symbol(1)`; if any dimension is an invalid expression, returns `ge::Symbol(0)`.

## Prototype

```cpp
const ge::Expression &GetSymbolShapeSize() const
```

## Parameters

None

## Return Value

Returns a read-only `ge::Expression` reference that represents the expression of the total number of elements in the current symbol shape.

## Constraints

The calculation result is cached internally; the cache is automatically invalidated when `Clear`, `AppendDim`, `SetDimNum`, or `SetDim` is called to modify dimensions.

## Example

```cpp
ge::Symbol s0("s0");
gert::SymbolShape shape({s0, ge::Symbol(16)});
const ge::Expression &elem_num = shape.GetSymbolShapeSize(); // s0 * 16
```
