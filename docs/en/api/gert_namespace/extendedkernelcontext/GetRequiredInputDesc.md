# GetRequiredInputDesc

<!-- md-trans-meta sourceCommit=12e39e447152a46fb7696784c5612d6a1bc8e355 translatedAt=2026-12-07T06:29:30.044Z pushedAt=2026-12-16T06:37:25.809Z nl=2 -->

## Function

Obtains the tensor description of the corresponding required input based on the input index in the operator prototype definition.

## Function Prototype

```cpp
const CompileTimeTensorDesc *GetRequiredInputDesc(const size_t ir_index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|ir_index|Input|Input index in the operator IR prototype definition, counting from 0.|

## Return Value

Returns a **CompileTimeTensorDesc** pointer. If index is invalid or the INPUT is not instantiated, a null pointer is returned.

For the definition of **CompileTimeTensorDesc**, see [CompileTimeTensorDesc](../compiletimetensordesc/CompileTimeTensorDesc.md).

## Constraints

None

## Example

```cpp
// Assume that KernelContext *context already exists.
auto extend_context = reinterpret_cast<ExtendedKernelContext *>(context);
// Assume that the 0th input of the operator's IR prototype is a normal input, and there is actually one input.
auto required_input_td = extend_context->GetRequiredInputDesc(0); // Obtain the tensor description of input 0.
```
