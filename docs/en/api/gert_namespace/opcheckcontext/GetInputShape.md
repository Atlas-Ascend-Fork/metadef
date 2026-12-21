# GetInputShape

<!-- md-trans-meta sourceCommit=4cabb5cfcea1e3151d4108a643b4c6ad3d4af6f0 translatedAt=2026-12-07T06:37:28.766Z pushedAt=2026-12-16T06:37:25.824Z nl=2 -->

## Function

Obtains the actual storage shape of an operator's input tensor.

## Function Prototype

```cpp
const gert::StorageShape* GetInputShape(int64_t index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Input index of the operator. This input index refers to the actual index after the operator is instantiated, not the index in the prototype definition.|

## Return Value

Returns a [StorageShape](../storageshape/StorageShape.md) structure, which represents the storage shape of the input tensor.

## Constraints

When using it, ensure that you do not modify the returned **StorageShape** and do not attempt to release it.

## Example

```cpp
const gert::StorageShape* GetInputShape(OpCheckContext* context) {
  int64_t index = 9;
  const gert::StorageShape* shape = context->GetInputShape(index);
  ...
}
```
