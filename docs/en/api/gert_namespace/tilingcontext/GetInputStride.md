# GetInputStride

<!-- md-trans-meta sourceCommit=c054ff03fefc0a835b560aeaee3d69813535afe9 translatedAt=2026-12-07T06:57:17.525Z pushedAt=2026-12-16T06:37:25.873Z nl=2 -->

## Function

Obtains the corresponding input stride pointer based on the operator input index. The input index here refers to the actual index after the operator is instantiated, not the index in the prototype definition.

> [!NOTE] Note
> This is a reserved API kept for future functionality, and is not supported in the current version.

## Function Prototype

```cpp
const Stride *GetInputStride(const size_t index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Operator input index, counted from 0.|

## Return Value

Pointer to the specified input stride. For the definition of the **Stride** type, see [Stride](../stride/Stride.md).

If the index is invalid or the tensor does not carry non-contiguous description information, a null pointer is returned.

## Constraints

None

## Example

```cpp
ge::graphStatus TilingForMul(TilingContext *context) {
  const auto *input_stride_0 = context->GetInputStride(0);
  if (input_stride_0 == nullptr) {
    return ge::GRAPH_FAILED;
  }
  // Use APIs such as input_stride_0->GetDimNum() to read the stride.
  ...
}
```
