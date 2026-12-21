# OutputTensorDesc

<!-- md-trans-meta sourceCommit=88e740562e470552c4f2d5e853c35ea7f5b0cdf8 translatedAt=2026-12-07T06:41:40.138Z pushedAt=2026-12-16T06:37:25.837Z nl=2 -->

## Function

Sets the tensor description information, which is used to construct the **ComputeNodeInfo** information in the base class **ExtendedKernelContext** of **KernelContext**.

## Function Prototype

```cpp
OpKernelContextBuilder &OutputTensorDesc(size_t index, ge::DataType dtype, ge::Format origin_format, ge::Format storage_format, const gert::ExpandDimsType &expand_dims_type = {})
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

Returns a reference to the **OpKernelContextBuilder** object for chained calls.

## Constraints

This API must be called before calling the **Build** method; otherwise, the constructed **KernelContext** will contain undefined data.
