# GetDim

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:46:50.151Z pushedAt=2026-12-16T06:37:25.850Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Obtains the read-only symbolic expression reference of the `idx` dimension.

## Prototype

```cpp
const ge::Expression &GetDim(size_t idx) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|idx|Input|Dimension index, counted from 0.|

## Return Value

Returns the read-only `ge::Expression` reference of the `idx` dimension.

## Constraints

The caller must ensure that `idx < GetDimNum()`. Out-of-bounds access is undefined behavior.

## Example

```cpp
gert::SymbolShape shape({ge::Symbol("s0"), ge::Symbol(16)});
const ge::Expression &dim0 = shape.GetDim(0U);
```
