# SetDim

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:48:47.324Z pushedAt=2026-12-16T06:37:25.853Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Sets the symbolic expression of the `idx`-th dimension.

## Prototype

```cpp
SymbolShape &SetDim(size_t idx, const ge::Expression &dim_value)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|idx|Input|Dimension index, counted from 0.|
|dim_value|Input|Dimension symbolic expression to be written.|

## Return Value

Returns reference `*this` of the current **SymbolShape** object, supporting chained calls.

## Constraints

The caller must ensure that `idx < GetDimNum()`. Out-of-bounds access is undefined behavior.

## Example

```cpp
gert::SymbolShape shape({ge::Symbol("s0"), ge::Symbol(16)});
shape.SetDim(1U, ge::Symbol(32));
```
