# GetTensorData

<!-- md-trans-meta sourceCommit=3fb6f9a6ae990c4a2b4fbaae032a5dfd39042c78 translatedAt=2026-12-07T06:54:35.913Z pushedAt=2026-12-16T06:37:25.864Z nl=2 -->

## Function

Obtains the data in a tensor and returns a read-only **TensorData** object.

## Function Prototype

```cpp
const TensorData &GetTensorData() const
```

## Parameters

None

## Return Value

Read-only reference to the tensor data.

For the definition of the **TensorData** type, see [TensorData](../tensordata/TensorData.md).

## Constraints

None

## Example

```cpp
StorageShape sh({1, 2, 3}, {1, 2, 3});
Tensor t = {sh, {ge::FORMAT_ND, ge::FORMAT_FRACTAL_NZ, {}}, kOnHost, ge::DT_FLOAT, nullptr};
auto a = reinterpret_cast<void *>(10);
t.MutableTensorData() = TensorData{a, nullptr}; // Set the new tensor data.
const auto &td = t.GetTensorData(); // TensorData{a, nullptr}
```
