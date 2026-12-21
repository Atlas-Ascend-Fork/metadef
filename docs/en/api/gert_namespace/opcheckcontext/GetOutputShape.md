# GetOutputShape

<!-- md-trans-meta sourceCommit=4cabb5cfcea1e3151d4108a643b4c6ad3d4af6f0 translatedAt=2026-12-07T06:38:29.901Z pushedAt=2026-12-16T06:37:25.825Z nl=2 -->

## Function

Obtains the actual storage shape of the operator output tensor.

## Function Prototype

```cpp
const gert::StorageShape* GetOutputShape(int64_t index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Operator output index. The output index here refers to the actual index after operator instantiation, not the index in the prototype definition.|

## Return Value

Returns the [StorageShape](../storageshape/StorageShape.md) structure, which represents the storage shape of the output tensor.

## Constraints

When using it, ensure that you do not modify the returned **StorageShape** and do not attempt to release it.

## Example

```cpp
const gert::StorageShape* GetOutputShape(OpCheckContext* context) {
  int64_t index = 9;
  const gert::StorageShape* shape = context->GetOutputShape(index);
  ...
}
```
