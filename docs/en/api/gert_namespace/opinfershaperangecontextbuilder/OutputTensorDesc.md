# OutputTensorDesc

<!-- md-trans-meta sourceCommit=4cee98f4c14c3e545cee6772da6484a8893d8228 translatedAt=2026-12-07T06:41:39.768Z pushedAt=2026-12-16T06:37:25.835Z nl=2 -->

## Function

Sets the tensor description information of the operator output, which is used to construct the **ComputeNodeInfo** information in **ExtendedKernelContext**, the base class of **InferShapeRangeContext**.

## Function Prototype

```cpp
OpInferShapeRangeContextBuilder &OutputTensorDesc(size_t index, ge::DataType dtype, ge::Format origin_format, ge::Format storage_format, const gert::ExpandDimsType &expand_dims_type = {})
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Index of the operator output instance.|
|dtype|Input|Data type of the output tensor.|
|origin_format|Input|Original format of the output tensor.|
|storage_format|Input|Storage format of the output tensor.|
|expand_dims_type|Input|Dimension expansion rule **ExpandDimsType** of the output tensor, defaulting to **{}**.|

## Return Value

**OpInferShapeRangeContextBuilder** object, which is used for chained calls.

## Constraints

Before calling the **Build** method, you must call this API; otherwise, the constructed **InferShapeRangeContext** will contain undefined data.
