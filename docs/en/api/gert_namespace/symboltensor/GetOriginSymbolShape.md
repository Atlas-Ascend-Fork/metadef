# GetOriginSymbolShape

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:50:30.140Z pushedAt=2026-12-16T06:37:25.856Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Gets the read-only reference to the original-format symbol shape.

## Prototype

```cpp
const SymbolShape &GetOriginSymbolShape() const
```

## Parameters

None

## Return Value

Returns the read-only [SymbolShape](../symbolshape/SymbolShape.md) reference.

## Constraints

None

## Example

```cpp
const gert::SymbolShape &origin_shape = tensor.GetOriginSymbolShape();
size_t rank = origin_shape.GetDimNum();
```
