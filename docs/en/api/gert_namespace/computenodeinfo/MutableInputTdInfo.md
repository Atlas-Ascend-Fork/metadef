# MutableInputTdInfo

<!-- md-trans-meta sourceCommit=1f02668a8241fcd61d65d288cbd1661b31695d36 translatedAt=2026-12-07T06:25:52.693Z pushedAt=2026-12-16T06:37:25.795Z nl=2 -->

## Function

Obtains the input tensor description of the operator based on the input index. Note that shape information that cannot be determined at compile time is not included in the tensor description (because the shape cannot be determined at compile time, the tensor description does not contain shape information).

## Function Prototype

```cpp
CompileTimeTensorDesc *MutableInputTdInfo(const size_t index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Index corresponding to the operator input, starting from 0.|

## Return Value

Returns the tensor description. The returned object is non-const, and a null pointer is returned when **index** \>= **GetInputsNum()**.

## Constraints

None

## Example

```cpp
  for (size_t i = 0; i < compute_node_info.GetInputsNum(); ++i) {
    auto td = compute_node_info.MutableInputTdInfo(i);
    ...
  }
```
