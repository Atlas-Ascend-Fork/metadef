# GetRequiredInputStride

<!-- md-trans-meta sourceCommit=c054ff03fefc0a835b560aeaee3d69813535afe9 translatedAt=2026-12-07T06:59:34.267Z pushedAt=2026-12-16T06:37:25.879Z nl=2 -->

## Function

Obtains the stride pointer of the corresponding required input tensor based on the input index in the operator prototype definition.

> [!NOTE] Note
> This is a reserved API for future functionality and is not supported in the current version.

## Function Prototype

```cpp
const Stride *GetRequiredInputStride(const size_t ir_index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|ir_index|Input|Index of the required input in the operator IR prototype definition, starting from 0.|

## Return Value

Stride pointer of the specified input tensor. For the definition of the **Stride** type, see [Stride](../stride/Stride.md).

If the input **ir\_index** is invalid or the tensor does not carry non-contiguous description information, a null pointer is returned.

## Constraints

None

## Example

```cpp
ge::graphStatus TilingForMul(TilingContext *context) {
  const auto *required_input_stride_0 = context->GetRequiredInputStride(0);
  if (required_input_stride_0 == nullptr) {
    return ge::GRAPH_FAILED;
  }
  // Use APIs such as required_input_stride_0->GetDimNum() to read the stride.
  ...
}
```
