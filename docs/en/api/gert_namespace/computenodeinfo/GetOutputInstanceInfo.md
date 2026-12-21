# GetOutputInstanceInfo

<!-- md-trans-meta sourceCommit=62ae15c742dd7c3e0e41285aaef126e812baebab translatedAt=2026-12-07T06:24:29.503Z pushedAt=2026-12-16T06:37:25.791Z nl=2 -->

## Function

Obtains the corresponding instantiated object based on the output index in the operator IR prototype.

## Function Prototype

```cpp
const AnchorInstanceInfo *GetOutputInstanceInfo(const size_t ir_index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|ir_index|Input|Output index defined in the operator IR prototype, starting from 0.|

## Return Value

When **ir_index** is less than **GetIrOutputsNum()**, the corresponding instantiation information pointer is returned; otherwise, **nullptr** is returned. The caller should check whether the pointer is null before use.

## Constraints

None

## Example

```cpp
for (size_t i = 0; i < ir_outputs.size(); ++i) {
  auto ins_info = compute_node_info.GetOutputInstanceInfo(i);
  ...
}
```
