# GetOptionalInputShape

<!-- md-trans-meta sourceCommit=b33ec8613e1cd151e99bea735ba9d16333b6054d translatedAt=2026-12-07T06:57:57.024Z pushedAt=2026-12-16T06:37:25.874Z nl=2 -->

## Function

Obtains the shape pointer of the corresponding optional input based on the input index in the operator prototype definition.

## Function Prototype

```cpp
const StorageShape *GetOptionalInputShape(const size_t ir_index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|ir_index|Input|Index of the optional input in the operator IR prototype definition, starting from 0.|

## Return Value

Pointer to the shape of the specified input. The shape contains the original shape and the runtime shape. For the definition of the **StorageShape** type, see [StorageShape](../storageshape/StorageShape.md).

If the input **ir\_index** is invalid or the input is not instantiated, a null pointer is returned.

## Constraints

None

## Example

```cpp
ge::graphStatus Tiling4ConcatD(TilingContext* context) {
  const StorageShape *shape_bias = context->GetOptionalInputShape(kBatchMatMulBiasIdx);
  ...
}
```
