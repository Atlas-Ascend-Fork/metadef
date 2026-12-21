# GetInputTensorRange

<!-- md-trans-meta sourceCommit=4c4c0874010a4cf17eda16ea896b7df8735f3029 translatedAt=2026-12-07T06:31:38.723Z pushedAt=2026-12-16T06:37:25.815Z nl=2 -->

## Function

Obtains the pointer to the input tensor range based on the operator input index. The input index here refers to the actual index after the operator is instantiated, not the index in the prototype definition.

## Function Prototype

```cpp
const TensorRange *GetInputTensorRange(const size_t index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Operator input index, counted from 0.|

## Return Value

Pointer of the **TensorRange** type, defined as follows:

```cpp
using TensorRange = Range<Tensor>;
```

If index is invalid, a null pointer is returned.

## Constraints

If the input is not set as data-dependent, calling this API to obtain the tensor range only retrieves the correct **shape**, **format**, and **datatype** information from the tensor, but cannot obtain the actual tensor data address (the obtained address is **nullptr**).

## Example

```cpp
const auto infer_shape_range_func = [](gert::InferShapeRangeContext *context) -> graphStatus {
  auto input_tensor_range = context->GetInputTensorRange(0U);
  auto output_shape_range = context->GetOutputShapeRange(0U);
  auto input_tensor = input_tensor_range->GetMax();
  auto shape_data = input_tensor->GetData<int64_t>();
  auto shape_size = input_tensor->GetShapeSize();
  // ... output_shape_range inference logic.
  return GRAPH_SUCCESS;
};
```
