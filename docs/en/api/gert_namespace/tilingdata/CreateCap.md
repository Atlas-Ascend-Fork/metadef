# CreateCap

<!-- md-trans-meta sourceCommit=1f02668a8241fcd61d65d288cbd1661b31695d36 translatedAt=2026-12-07T07:04:23.162Z pushedAt=2026-12-16T06:37:25.889Z nl=2 -->

## Function

Creates a **TilingData** instance with the specified maximum capacity.

## Function Prototype

```cpp
static std::unique_ptr<uint8_t[]> CreateCap(const size_t cap_size)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|cap_size|Input|Maximum capacity, in bytes.|

## Return Value

`std::unique_ptr<uint8_t[]>` buffer holder that owns the contiguous memory buffer where the created instance resides. The **TilingData** instance is located at the start of the buffer. The caller obtains the buffer address through the holder's **get()** and casts it to a TilingData pointer for use. The instance remains valid for the lifetime of the holder.

## Constraints

None

## Example

```cpp
auto td_buf = TilingData::CreateCap(100U);
auto td = reinterpret_cast<TilingData *>(td_buf.get());
```
