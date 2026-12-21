# Append

<!-- md-trans-meta sourceCommit=3ed9b7316679818474e4ff3228863105a9ae461d translatedAt=2026-12-07T07:03:18.892Z pushedAt=2026-12-16T06:37:25.886Z nl=2 -->

## Function

Appends tiling data to the end. If the appended data exceeds the maximum storable length, the append operation fails.

## Prototype

```cpp
template<typename T, typename std::enable_if<std::is_standard_layout<T>::value, int>::type = 0>  ge::graphStatus Append(const T &data)

template<typename T, typename std::enable_if<std::is_standard_layout<T>::value, int>::type = 0>  ge::graphStatus Append(const T *data, size_t append_num)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|**T**|Input|Type of the tiling data to be appended.|
|**data**|Input|Reference type: instance of the tiling data to append. Pointer type: start address of the tiling data to append.|
|**append_num**|Input|Number of tiling data elements to append. A total of **append_num** tiling data elements of type **T** are appended.|

## Return Value

- Returns **ge::GRAPH\_SUCCESS** on success.
- **Append(const T &data)** returns **ge::GRAPH\_FAILED** on failure.
- Append(const T *data, size_t append\_num) on failure: returns **ge::GRAPH\_MUL\_OVERFLOW** if the product of **sizeof(T)** and **append\_num** overflows; returns **ge::GRAPH\_ADD\_OVERFLOW** if the length addition overflows or the added data exceeds the capacity.

## Constraints

The appended tiling data must conform to **standard\_layout**, that is, flat memory layout.

## Example

```cpp
auto td_buf = TilingData::CreateCap(100U);
auto td = reinterpret_cast<TilingData *>(td_buf.get());

// 1. Append a single tiling data element.
struct AppendData {
  int a = 10;
  int b = 100;
};
AppendData ad;
auto ret = td->Append<AppendData>(ad); // ge::GRAPH_SUCCESS

// 2. Append an array with sufficient remaining capacity.
constexpr size_t kAppendNum = 10U;
int32_t append_data[kAppendNum] = {0};
auto append_ret = td->Append<int32_t>(append_data, kAppendNum); // ge::GRAPH_SUCCESS

// 3. Append an array that exceeds the remaining capacity.
constexpr size_t kOverCapNum = 50U;
int32_t over_cap_data[kOverCapNum] = {0};
auto over_cap_ret = td->Append<int32_t>(over_cap_data, kOverCapNum); // ge::GRAPH_ADD_OVERFLOW
```
