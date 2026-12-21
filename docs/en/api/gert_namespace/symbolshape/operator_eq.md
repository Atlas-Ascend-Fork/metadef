# operator==

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:48:05.238Z pushedAt=2026-12-16T06:37:25.852Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Determines whether the current **SymbolShape** is equal to another **SymbolShape**. The two shapes are considered equal when their dimensions are equal and, in the dimension-by-dimension comparison, the expressions at positions where `IsValid()` returns **true** on both sides are equal. A dimension is considered equal if either side is an invalid expression.

## Prototype

```cpp
bool operator==(const SymbolShape &rht) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|rht|Input|Another **SymbolShape** object to compare.|

## Return Value

Returns `true` if the two shapes are equal, and `false` otherwise.

## Constraints

None

## Example

```cpp
ge::Symbol s0("s0");
gert::SymbolShape shape0({s0, ge::Symbol(16)});
gert::SymbolShape shape1({s0, ge::Symbol(16)});
bool is_same = (shape0 == shape1); // true
```
