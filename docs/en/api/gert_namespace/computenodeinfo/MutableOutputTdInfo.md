# MutableOutputTdInfo

<!-- md-trans-meta sourceCommit=1f02668a8241fcd61d65d288cbd1661b31695d36 translatedAt=2026-12-07T06:26:17.828Z pushedAt=2026-12-16T06:37:25.796Z nl=2 -->

## Function

Obtains the output tensor description of the operator. Note that shape information that cannot be determined at compile time is not included in the tensor description (because the shape cannot be determined at compile time, the tensor description does not contain shape information).

## Function Prototype

```cpp
CompileTimeTensorDesc *MutableOutputTdInfo(const size_t index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Index corresponding to the operator output, counting from 0.|

## Return Value

Tensor description. The returned object is non-const. When index\>=GetOutputsNum(), a null pointer is returned.

## Constraints

None

## Example

```cpp
for (size_t i = 0; i < node->GetAllOutDataAnchorsSize(); ++i) {
    auto td = compute_node_info.MutableOutputTdInfo(i);
    ...
}
```
