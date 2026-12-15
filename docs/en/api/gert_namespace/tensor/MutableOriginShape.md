# MutableOriginShape

<!-- md-trans-meta sourceCommit=ea046bd50b7a6b8b6ef9ddbedb3c55664c72b8ae translatedAt=2026-10-09T04:16:36.415Z pushedAt=2026-10-15T03:48:05.034Z -->

## Function

Obtains the original shape of the **Tensor**.

## Function Prototype

```cpp
Shape &MutableOriginShape()
```

## Parameters

None

## Return Value

Reference to the original shape.

For the definition of the **Shape** type, see [Shape](../shape/Shape.md).

## Constraints

None

## Example

```cpp
gert::StorageShape sh({1, 2, 3}, {2, 1, 3});
gert::Tensor t = {sh, {ge::FORMAT_ND, ge::FORMAT_FRACTAL_NZ, {}}, gert::kOnHost, ge::DT_FLOAT, nullptr};
auto &shape = t.MutableOriginShape();
shape.SetDim(0, 4);
```
