# OutputIsView

<!-- md-trans-meta sourceCommit=4e5570d3fdc4963e8a35c8d204b06a301f37f6f5 translatedAt=2026-12-07T07:00:42.525Z pushedAt=2026-12-16T06:37:25.881Z nl=2 -->

## Function

Checks whether the corresponding output carries non-contiguous description information based on the operator output index. The output index here refers to the actual index after operator instantiation, not the index in the prototype definition.

Returning **true** only indicates that the stride and offset of the output can be obtained through **GetOutputStride**/**GetOutputOffset**. It does not mean that the output is actually a non-contiguous tensor; the output may be a contiguous tensor carrying the default stride.

> [!NOTE] Note
> This is a reserved API for future functionality and is not supported in the current version.

## Prototype

```cpp
bool OutputIsView(const size_t index) const
```

## Parameters

| Parameter | Input/Output | Description |
|--|--|--|
| index | Input | Operator output index, starting from 0. |

## Return Value

Returns whether the output tensor carries non-contiguous description information:

- **true**: The output tensor carries non-contiguous description information.
- **false**: The index is invalid or the output tensor does not carry non-contiguous description information.

## Constraints

None

## Example

```cpp
ge::graphStatus TilingForMul(TilingContext *context) {
  auto output_is_view_0 = context->OutputIsView(0);
  ...
}
```
