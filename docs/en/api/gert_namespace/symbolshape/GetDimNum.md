# GetDimNum

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:47:21.008Z pushedAt=2026-12-16T06:37:25.851Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Obtains the number of dimensions of **SymbolShape**.

## Prototype

```cpp
size_t GetDimNum() const
```

## Parameters

None

## Return Value

Returns the number of dimensions, of type `size_t`; a dimension count of 0 indicates a scalar.

## Constraints

None

## Example

```cpp
gert::SymbolShape shape({ge::Symbol("s0"), ge::Symbol(16)});
size_t rank = shape.GetDimNum(); // 2
```
