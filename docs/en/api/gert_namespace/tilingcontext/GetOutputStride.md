# GetOutputStride

<!-- md-trans-meta sourceCommit=c054ff03fefc0a835b560aeaee3d69813535afe9 translatedAt=2026-12-07T06:58:40.075Z pushedAt=2026-12-16T06:37:25.877Z nl=2 -->

## Function

Obtains the corresponding output Stride pointer based on the operator output index. The output index here refers to the actual index after the operator is instantiated, not the index in the prototype definition.

> [!NOTE]NOTE
> This interface is reserved for future functionality and is not supported in the current version.

## Function Prototype

```cpp
const Stride *GetOutputStride(const size_t index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Operator output index, starting from 0.|

## Return Value

Specified input stride pointer. For the definition of the **Stride** type, see [Stride](../stride/Stride.md).

If the index is invalid or the tensor does not carry non-contiguous description information, a null pointer is returned.

## Constraints

None

## Example

```cpp
ge::graphStatus TilingForMul(TilingContext *context) {
  const auto *output_stride_0 = context->GetOutputStride(0);
  if (output_stride_0 == nullptr) {
    return ge::GRAPH_FAILED;
  }
  // Use APIs such as output_stride_0->GetDimNum() to read the stride.
  ...
}
```
