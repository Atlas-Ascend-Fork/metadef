# SetOriginSymbolShape

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:51:51.488Z pushedAt=2026-12-16T06:37:25.859Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Sets the original format symbol shape of a **SymbolTensor**.

## Prototype

```cpp
void SetOriginSymbolShape(const SymbolShape &ori_symbol_shape)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|ori_symbol_shape|Input|Original format symbol shape to be set. See [SymbolShape](../symbolshape/SymbolShape.md).|

## Return Value

None

## Constraints

None

## Example

```cpp
gert::SymbolShape out_shape({ge::Symbol("s0"), ge::Symbol(16)});
out_tensor->SetOriginSymbolShape(out_shape);
```
