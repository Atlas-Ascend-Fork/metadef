# TilingInputsDataDependency

<!-- md-trans-meta sourceCommit=4c4c0874010a4cf17eda16ea896b7df8735f3029 translatedAt=2026-12-07T06:40:54.228Z pushedAt=2026-12-16T06:37:25.833Z nl=2 -->

## Function

Marks which input tensor value of the operator the tiling computation depends on, and marks the positions where the tiling computation can be executed.

## Function Prototype

```cpp
OpImplRegisterV2 &TilingInputsDataDependency(std::initializer_list<int32_t> inputs)
OpImplRegisterV2 &TilingInputsDataDependency(std::initializer_list<int32_t> inputs, std::initializer_list<TilingPlacement> placements)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|inputs|Input|Specifies the list of input indexes that the operator tiling computation depends on. For example, inputs={0, 3} indicates that the tiling computation of this operator depends on the tensor values of the 0th and 3rd inputs.|
|placements|Input|Specifies the positions where the operator tiling computation can be executed. **0** indicates that execution on the host is supported, and **1** indicates that execution on the AI CPU is supported. If this parameter is not included, only execution on the host is supported.|

## Return Value

Returns the **OpImplRegisterV2** object of the operator, which additionally registers the value of the *index*-th tensor of the input that the operator tiling value depends on, as well as the executable position.

## Constraints

None
