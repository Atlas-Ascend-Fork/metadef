# SetOffset

<!-- md-trans-meta sourceCommit=badfebe1d4c21fb65a095b9353295bfa97cb96cc translatedAt=2026-12-07T06:56:24.710Z pushedAt=2026-12-16T06:37:25.869Z nl=2 -->

## Function

Sets the offset in the tensor, where the offset is in units of tensor elements.

## Function Prototype

```cpp
void SetOffset(const int64_t offset)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|offset|Input|Offset of the tensor, in units of tensor elements.|

## Return Value

None

## Constraints

None

## Example

```cpp
StorageShape sh({1, 2, 3}, {1, 2, 3});
Stride str({6, 3, 1});
TensorV2 t = {sh, {ge::FORMAT_ND, ge::FORMAT_FRACTAL_NZ, {}}, kOnHost, ge::DT_FLOAT, nullptr,nullptr, str, 0};
t.SetOffset(10);
auto offset = t.GetOffset(); // 10
```
