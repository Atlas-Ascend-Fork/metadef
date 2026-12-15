# SetDim

<!-- md-trans-meta sourceCommit=ea046bd50b7a6b8b6ef9ddbedb3c55664c72b8ae translatedAt=2026-10-09T03:59:32.001Z pushedAt=2026-10-15T03:48:04.996Z -->

## Function

Writes a dimension value to the specified axis slot. The shape rank is managed
by `SetDimNum` and `AppendDim`.

## Function Prototype

```cpp
void SetDim(size_t idx, const int64_t dim_value)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|idx|Input|Zero-based axis index. Valid indices are less than `kMaxDimNum`.|
|dim_value|Input|Dimension value to set for the axis specified by **idx**.|

## Return Value

None

## Constraints

Use `SetDimNum` to include a dimension written beyond the current rank, or use
`AppendDim` to add the next dimension and increment the rank in one call.

## Example

```cpp
gert::Shape shape({2});
shape.SetDim(1U, 3);
auto rank_before = shape.GetDimNum(); // 1
shape.SetDimNum(2U);
auto size = shape.GetShapeSize(); // 6
```
