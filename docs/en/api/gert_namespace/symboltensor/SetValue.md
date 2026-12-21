# SetValue

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:52:38.070Z pushedAt=2026-12-16T06:37:25.860Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Sets the symbol value at position `idx`.

## Prototype

```cpp
SymbolTensor &SetValue(size_t idx, const ge::Expression &value)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|idx|Input|Symbol value index, counting from 0.|
|value|Input|Symbol value expression to be written.|

## Return Value

Returns reference `*this` of the current **SymbolTensor** object, supporting chained calls.

## Constraints

Before calling, initialize the symbol value space through [SetValueCount](SetValueCount.md) or a constructor with symbol values, and ensure that `idx < GetValueCount()`. If the symbol value space is not initialized, the call does not perform the write.

## Example

```cpp
out_tensor->SetValueCount(1U);
out_tensor->SetValue(0U, ge::Symbol(4));
```
