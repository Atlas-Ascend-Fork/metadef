# AppendDim

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:46:24.291Z pushedAt=2026-12-16T06:37:25.849Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Appends a dimension symbol expression to the end of **SymbolShape**.

## Prototype

```cpp
SymbolShape &AppendDim(const ge::Expression &dim_value)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|dim_value|Input|Dimension symbol expression to append.|

## Return Value

Returns reference `*this` of the current **SymbolShape** object, supporting chained calls.

## Constraints

None

## Example

```cpp
gert::SymbolShape shape;
shape.AppendDim(ge::Symbol("s0")).AppendDim(ge::Symbol(16));
```
