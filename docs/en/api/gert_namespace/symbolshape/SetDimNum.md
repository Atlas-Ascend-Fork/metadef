# SetDimNum

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:49:12.532Z pushedAt=2026-12-16T06:37:25.854Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Sets the number of dimensions of **SymbolShape**.

## Prototype

```cpp
SymbolShape &SetDimNum(size_t dim_num)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|`dim_num`|Input|Target number of dimensions.|

## Return Value

Returns reference `*this` of the current **SymbolShape** object, which supports chained calls.

## Constraints

If the specified `dim_num` is greater than the current number of dimensions, the expanded dimensions are invalid `ge::Expression` objects created by the default constructor. They must be assigned dimension by dimension using [SetDim](SetDim.md) before use.

## Example

```cpp
gert::SymbolShape shape;
shape.SetDimNum(2U);
shape.SetDim(0U, ge::Symbol("s0"));
shape.SetDim(1U, ge::Symbol(16));
```
