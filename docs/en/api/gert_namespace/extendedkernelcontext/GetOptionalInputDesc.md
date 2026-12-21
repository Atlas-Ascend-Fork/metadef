# GetOptionalInputDesc

<!-- md-trans-meta sourceCommit=d3486a3bfc7ee1bfaea8531315e8e7eaa51889e1 translatedAt=2026-12-07T06:28:35.931Z pushedAt=2026-12-16T06:37:25.806Z nl=2 -->

## Function

Obtains the tensor description of the corresponding optional input based on the input index in the operator prototype definition.

## Function Prototype

```cpp
const CompileTimeTensorDesc *GetOptionalInputDesc(const size_t ir_index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|ir_index|Input|Input index in the operator IR prototype definition, counted from 0.|

## Return Value

Pointer to the input **TensorDesc**. A null pointer is returned when the input index is invalid or when the input is not instantiated.

For the definition of **CompileTimeTensorDesc**, see [CompileTimeTensorDesc](../compiletimetensordesc/CompileTimeTensorDesc.md).

## Constraints

None

## Example

```cpp
// Assume that KernelContext *context already exists.
auto extend_context = reinterpret_cast<ExtendedKernelContext *>(context);
// Case 1: Assume that input 0 of the IR prototype of an operator is an optional input, and there is actually one input.
auto optional_input_td_with_instance = extend_context->GetOptionalInputDesc(0); // Obtain the tensor description of optional input 0.
// Case 2: Assume that input 0 of the IR prototype of an operator is an optional input, and there is actually no input.
auto optional_input_td_without_instance = extend_context->GetOptionalInputDesc(0);
if (optional_input_td_without_instance == nullptr) {
  // This optional input is not instantiated.
}
```
