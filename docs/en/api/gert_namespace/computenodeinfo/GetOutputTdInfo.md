# GetOutputTdInfo

<!-- md-trans-meta sourceCommit=1f02668a8241fcd61d65d288cbd1661b31695d36 translatedAt=2026-12-07T06:25:06.287Z pushedAt=2026-12-16T06:37:25.792Z nl=2 -->

## Function

Obtains the tensor description of the specified output of the operator. Note that shape information that cannot be determined at compile time is not included in the tensor description (because the shape cannot be determined at compile time, the tensor description does not contain shape information).

## Function Prototype

```cpp
const CompileTimeTensorDesc *GetOutputTdInfo(const size_t index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Output index of the operator, counting from 0.|

## Return Value

Returns const-type tensor description information. If **index** \>= **GetOutputsNum(),** a null pointer is returned.

## Constraints

None

## Example

```cpp
auto compute_node_info = extend_kernel_context->GetComputeNodeInfo();
auto output_td = compute_node_info->GetOutputTdInfo(output_index);
```
