# SetValueCount

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:53:04.505Z pushedAt=2026-12-16T06:37:25.861Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Sets the number of symbol values of a **SymbolTensor**. If no symbol value exists, the symbol value storage is initialized so that `HasValue()` returns `true`.

## Prototype

```cpp
SymbolTensor &SetValueCount(size_t value_count)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|value_count|Input|Number of symbol values.|

## Return Value

Returns reference `*this` of the current **SymbolTensor** object, supporting chained calls.

## Constraints

If the specified `value_count` is greater than the current value, the expanded elements are default-constructed invalid `ge::Expression` objects and must be assigned one by one using [SetValue](SetValue.md) before use.

## Example

```cpp
out_tensor->SetValueCount(2U);
out_tensor->SetValue(0U, ge::Symbol("s0")).SetValue(1U, ge::Symbol(16));
```
