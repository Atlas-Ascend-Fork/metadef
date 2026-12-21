# GetOptionalInputStride

<!-- md-trans-meta sourceCommit=c054ff03fefc0a835b560aeaee3d69813535afe9 translatedAt=2026-12-07T06:58:11.614Z pushedAt=2026-12-16T06:37:25.875Z nl=2 -->

## Function

Obtains the stride pointer of the corresponding optional input tensor based on the input index in the operator prototype definition.

> [!NOTE] Note
> This is a reserved API for future functionality and is not supported in the current version.

## Function Prototype

```cpp
const Stride *GetOptionalInputStride(const size_t ir_index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|ir_index|Input|Index of the optional input in the operator IR prototype definition, starting from 0.|

## Return Value

Stride pointer of the input tensor specified by **ir\_index**. For the definition of the **Stride** type, see [Stride](../stride/Stride.md).

If the input **ir\_index** is invalid, the input is not instantiated, or the tensor does not carry non-contiguous description information, a null pointer is returned.

## Constraints

None

## Example

```cpp
ge::graphStatus TilingForMul(TilingContext *context) {
  const auto *option_input_stride_0 = context->GetOptionalInputStride(0);
  if (option_input_stride_0 == nullptr) {
    return ge::GRAPH_FAILED;
  }
  // Use APIs such as option_input_stride_0->GetDimNum() to read the stride.
  ...
}
```
