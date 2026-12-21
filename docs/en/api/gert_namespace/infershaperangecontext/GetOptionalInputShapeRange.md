# GetOptionalInputShapeRange

<!-- md-trans-meta sourceCommit=6fa5973e739eec9014f5ffc0c0bcbc527d00e79d translatedAt=2026-12-07T06:31:46.518Z pushedAt=2026-12-16T06:37:25.814Z nl=2 -->

## Function

Obtains the pointer to the optional input shape range corresponding to the input index defined in the operator prototype.

## Function Prototype

```cpp
const Range<Shape> *GetOptionalInputShapeRange(const size_t ir_index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|ir_index|Input|Input index defined in the operator IR prototype, counted from 0.|

## Return Value

Returns the shape range pointer. If **ir\_index** is invalid or the **input** is not instantiated, a null pointer is returned.

## Constraints

None

## Example

```cpp
const auto infer_shape_range_func = [](gert::InferShapeRangeContext *context) -> graphStatus {
  auto input_shape_range = context->GetOptionalInputShapeRange(0U);
  if (input_shape_range == nullptr) {
    return GRAPH_FAILED;
  }
  auto output_shape_range = context->GetOutputShapeRange(0U);
  output_shape_range->SetMin(const_cast<gert::Shape *>(input_shape_range->GetMin()));
  output_shape_range->SetMax(const_cast<gert::Shape *>(input_shape_range->GetMax()));
  return GRAPH_SUCCESS;
};
```
