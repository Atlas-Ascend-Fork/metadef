# CalcTotalSize

<!-- md-trans-meta sourceCommit=ef066087dee28cb36defb6a65e02d527d0553bf3 translatedAt=2026-12-07T07:03:52.868Z pushedAt=2026-12-16T06:37:25.887Z nl=2 -->

## Function

Calculates the memory space occupied by a **TilingData** instance based on the maximum capacity.

## Function Prototype

```cpp
static ge::graphStatus CalcTotalSize(const size_t cap_size, size_t &total_size)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|cap_size|Input|Maximum capacity, in bytes.|
|total_size|Output|Memory space, in bytes.|

## Return Value

- Returns **ge::GRAPH\_SUCCESS** on success.
- Returns **ge::GRAPH\_FAILED** on failure.

## Constraints

None

## Example

```cpp
auto td_buf = TilingData::CreateCap(100U);
auto td = reinterpret_cast<TilingData *>(td_buf.get());
size_t total_size = 0U;
auto ret = TilingData::CalcTotalSize(td->GetCapacity(), total_size); // total_size = 100 + sizeof(TilingData)
```
