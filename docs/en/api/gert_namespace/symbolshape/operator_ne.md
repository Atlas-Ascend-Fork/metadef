# operator!=

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:48:19.441Z pushedAt=2026-12-16T06:37:25.853Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Determines whether the current **SymbolShape** is not equal to another **SymbolShape**, which is equivalent to `!(*this == rht)`.

## Prototype

```cpp
bool operator!=(const SymbolShape &rht) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|rht|Input|Another **SymbolShape** object to be compared.|

## Return Value

`true` indicates not equal, and `false` indicates equal.

## Constraints

None

## Example

```cpp
ge::Symbol s0("s0");
gert::SymbolShape shape0({s0, ge::Symbol(16)});
gert::SymbolShape shape1({s0, ge::Symbol(32)});
bool is_diff = (shape0 != shape1); // true
```
