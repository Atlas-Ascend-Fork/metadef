# InputIsView

<!-- md-trans-meta sourceCommit=4e5570d3fdc4963e8a35c8d204b06a301f37f6f5 translatedAt=2026-12-07T07:00:14.563Z pushedAt=2026-12-16T06:37:25.881Z nl=2 -->

## Function

Checks whether the corresponding input carries non-contiguous description information based on the operator input index. The input index here refers to the actual index after operator instantiation, not the index in the prototype definition.

Returning **true** only indicates that the stride and offset of the input can be obtained through **GetInputStride**/**GetInputOffset**. It does not mean that the input is actually a non-contiguous tensor. The input may be a contiguous tensor carrying the default stride.

## Prototype

```cpp
bool InputIsView(const size_t index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Operator input index, counted from 0.|

## Return Value

Returns whether the input tensor carries non-contiguous description information:

- **true**: The input tensor carries non-contiguous description information.
- **false**: The index is invalid or the input tensor does not carry non-contiguous description information.

## Constraints

None

## Example

```cpp
ge::graphStatus TilingForMul(TilingContext *context) {
  bool input_is_view_0 = context->InputIsView(0);
  ...
}
```
