# GetOutputDesc

<!-- md-trans-meta sourceCommit=1f02668a8241fcd61d65d288cbd1661b31695d36 translatedAt=2026-12-07T06:29:18.451Z pushedAt=2026-12-16T06:37:25.807Z nl=2 -->

## Function

Obtains the tensor description of the corresponding output based on the operator output index. The output index here refers to the actual index after operator instantiation, not the index in the prototype definition.

## Function Prototype

```cpp
const CompileTimeTensorDesc *GetOutputDesc(const size_t index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Operator output index, counting from 0.|

## Return Value

Pointer to the output **TensorDesc**. If the output index is invalid, a null pointer is returned.

For the definition of **CompileTimeTensorDesc**, see [CompileTimeTensorDesc](../compiletimetensordesc/CompileTimeTensorDesc.md).

## Constraints

None

## Example

```cpp
// Assume that KernelContext *context already exists.
auto extend_context = reinterpret_cast<ExtendedKernelContext *>(context);
for (size_t idx = 0; idx < extend_context->GetComputeNodeInfo()->GetOutputsNum(); ++idx) {
  auto output_td = extend_context->GetOutputDesc(idx);
  ...
}
```
