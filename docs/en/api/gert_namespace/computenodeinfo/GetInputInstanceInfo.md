# GetInputInstanceInfo

<!-- md-trans-meta sourceCommit=62ae15c742dd7c3e0e41285aaef126e812baebab translatedAt=2026-12-07T06:24:21.986Z pushedAt=2026-12-16T06:37:25.790Z nl=2 -->

## Function

Obtains the corresponding instantiated object based on the input index in the operator IR prototype.

## Function Prototype

```cpp
const AnchorInstanceInfo *GetInputInstanceInfo(const size_t ir_index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|ir_index|Input|Input index in the operator IR prototype definition, counted from 0.|

## Return Value

When **ir_index** is less than **GetIrInputsNum()**, a pointer to the corresponding instance information is returned; otherwise, **nullptr** is returned. The caller should check whether the pointer is null before use.

## Constraints

None

## Example

```cpp
for (size_t i = 0; i < ir_inputs.size(); ++i) {
  auto ins_info = compute_node_info.GetInputInstanceInfo(i);
  ...
}
```
