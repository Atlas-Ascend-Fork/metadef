# Expand

<!-- md-trans-meta sourceCommit=8f1eb330fd6f56b94c4c06dcba315b781e2d328c translatedAt=2026-12-07T07:04:23.799Z pushedAt=2026-12-16T06:37:25.888Z nl=2 -->

## Function

Expands **TilingData** by the specified size.

## Function Prototype

```cpp
void *Expand(size_t size)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|size|Input|Size to expand, in bytes.|

## Return Value

Returns the memory address of **TilingData** after expansion by specified **size**.

## Constraints

The total size after expansion must not exceed the maximum capacity of **TilingData**.

## Example

```cpp
auto td_buf = TilingData::CreateCap(100U);
auto td = reinterpret_cast<TilingData *>(td_buf.get());
auto ptr = td->Expand(64U);
size_t cap = td->GetCapacity(); // 100U
```
