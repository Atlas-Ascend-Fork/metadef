# GetInputTdInfo

<!-- md-trans-meta sourceCommit=1f02668a8241fcd61d65d288cbd1661b31695d36 translatedAt=2026-12-07T06:24:26.268Z pushedAt=2026-12-16T06:37:25.791Z nl=2 -->

## Function

Obtains the corresponding input tensor descriptor of the operator based on the input index. Note that shape information that cannot be determined at compile time is not included in the tensor descriptor (because the shape cannot be determined at compile time, this tensor descriptor does not contain shape information).

## Function Prototype

```cpp
const CompileTimeTensorDesc *GetInputTdInfo(const size_t index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Input index of the operator, counted from 0.|

## Return Value

Returns the const-qualified tensor description information. When index\>=GetInputsNum(), a null pointer is returned.

## Constraints

None

## Example

```cpp
auto compute_node_info = extend_kernel_context->GetComputeNodeInfo();
auto input_td = compute_node_info->GetInputTdInfo(input_index);
```
