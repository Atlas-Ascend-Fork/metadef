# GetRequiredInputTensorRange

<!-- md-trans-meta sourceCommit=4c4c0874010a4cf17eda16ea896b7df8735f3029 translatedAt=2026-12-07T06:32:09.955Z pushedAt=2026-12-16T06:37:25.815Z nl=2 -->

## Function

Obtains the pointer to the required input tensor range based on the input index in the operator prototype definition.

## Function Prototype

```cpp
const TensorRange *GetRequiredInputTensorRange(const size_t ir_index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|ir_index|Input|Index of the required input in the operator IR prototype definition, counted from 0.|

## Return Value

**TensorRange**-type pointer, defined as follows:

```cpp
using TensorRange = Range<Tensor>;
```

If **ir\_index** is invalid, a null pointer is returned.

## Constraints

If the input is not set as a data dependency, calling this API to obtain the tensor range can only retrieve the correct **shape**, **format**, and **datatype** information from the tensor, but cannot obtain the actual tensor data address (the obtained address is **nullptr**).

## Example

```cpp
const auto infer_shape_range_func = [](gert::InferShapeRangeContext *context) -> graphStatus {
  auto input_shape_range = context->GetRequiredInputTensorRange(0U);
  if (input_shape_range == nullptr) {
    return ge::GRAPH_FAILED;
  }
  auto output_shape_range = context->GetOutputShapeRange(0U);
  *output_shape_range->GetMin() = input_shape_range->GetMin()->GetStorageShape();
  *output_shape_range->GetMax() = input_shape_range->GetMax()->GetStorageShape();
  return GRAPH_SUCCESS;
};
```
