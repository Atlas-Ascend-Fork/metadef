# GetOffset

<!-- md-trans-meta sourceCommit=1c7cb38454dbd392f5cab77093d78f7d4b05267d translatedAt=2026-12-07T06:55:53.548Z pushedAt=2026-12-16T06:37:25.869Z nl=2 -->

## Function

Obtains the offset in the tensor. The offset is measured in tensor elements.

## Function Prototype

```cpp
int64_t GetOffset() const
```

## Parameters

None

## Return Value

Offset in the tensor, measured in tensor elements.

## Constraints

None

## Example

```cpp
StorageShape sh({1, 2, 3}, {1, 2, 3});
Stride str({6, 3, 1});
TensorV2 t = {sh, {ge::FORMAT_ND, ge::FORMAT_FRACTAL_NZ, {}}, kOnHost, ge::DT_FLOAT, nullptr,nullptr, str, 10};
auto offset = t.GetOffset(); // 10
```
