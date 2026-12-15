# SetStride

<!-- md-trans-meta sourceCommit=ea046bd50b7a6b8b6ef9ddbedb3c55664c72b8ae translatedAt=2026-10-09T04:09:34.001Z pushedAt=2026-10-15T03:48:05.019Z -->

## Function

Writes a stride value to the specified axis slot. The rank is managed by
`SetDimNum` and `AppendStride`.

## Function Prototype

```cpp
void SetStride(size_t idx, const int64_t stride)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|idx|Input|Zero-based axis index. Valid indices are less than `kMaxDimNum`.|
|stride|Input|Stride set for the **idx** axis.|

## Return Value

None

## Constraints

Use `SetDimNum` to include a stride written beyond the current rank, or use
`AppendStride` to add the next stride and increment the rank in one call.

## Example

```cpp
gert::Stride stride({32});
stride.SetStride(1U, 1);
auto rank_before = stride.GetDimNum(); // 1
stride.SetDimNum(2U);
auto rank_after = stride.GetDimNum(); // 2
```
