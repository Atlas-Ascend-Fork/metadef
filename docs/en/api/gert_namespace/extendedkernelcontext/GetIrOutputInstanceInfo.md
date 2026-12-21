# GetIrOutputInstanceInfo

<!-- md-trans-meta sourceCommit=a146f048287d6f7e80c48502a3716e8fae62dd9d translatedAt=2026-12-07T06:28:25.551Z pushedAt=2026-12-16T06:37:25.805Z nl=2 -->

## Function

Obtains the instantiation information of the corresponding output based on the output index in the operator IR prototype definition.

## Function Prototype

```cpp
const AnchorInstanceInfo *GetIrOutputInstanceInfo(const size_t ir_index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|ir_index|Input|Output index in the operator IR prototype definition, counted from 0.|

## Return Value

Instantiation information of the specified input.

For the definition of **AnchorInstanceInfo**, see [AnchorInstanceInfo](../anchorinstanceinfo/AnchorInstanceInfo.md).

## Constraints

None

## Example

```cpp
// Assume that KernelContext *context already exists.
auto extend_context = reinterpret_cast<ExtendedKernelContext *>(context);
for (size_t idx = 0; idx < extend_context->GetComputeNodeInfo()->GetIrOutputsNum(); ++idx) {
  auto output_instance = extend_context->GetIrOutputInstanceInfo(idx);
  ...
}
```
