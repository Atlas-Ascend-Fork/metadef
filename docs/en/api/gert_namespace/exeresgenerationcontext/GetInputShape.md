# GetInputShape

<!-- md-trans-meta sourceCommit=4e26a5268c441109dadab9fcc9bd17c4698e89cd translatedAt=2026-12-07T06:27:44.167Z pushedAt=2026-12-16T06:37:25.801Z nl=2 -->

## Function

Obtains the actual storage shape of an operator input tensor.

## Function Prototype

```cpp
const gert::StorageShape* GetInputShape(int64_t index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Operator input index. This input index refers to the actual index after operator instantiation, not the index in the prototype definition.|

## Return Value

Returns the [StorageShape](../storageshape/StorageShape.md) structure, which represents the storage shape of the input tensor.

## Constraints

When using it, ensure that you do not modify or attempt to release the returned **StorageShape**.

## Example

```cpp
const gert::StorageShape* GetInputShape(ExeResGenerationContext* context) {
  int64_t index = 9;
  const gert::StorageShape* shape = context->GetInputShape(index);
  ...
}
```
