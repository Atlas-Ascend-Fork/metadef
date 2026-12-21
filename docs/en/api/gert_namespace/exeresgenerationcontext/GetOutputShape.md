# GetOutputShape

<!-- md-trans-meta sourceCommit=4e26a5268c441109dadab9fcc9bd17c4698e89cd translatedAt=2026-12-07T06:28:04.284Z pushedAt=2026-12-16T06:37:25.803Z nl=2 -->

## Function

Obtains the actual storage shape of an operator output tensor.

## Function Prototype

```cpp
const gert::StorageShape* GetOutputShape(int64_t index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Operator output index. The output index here refers to the actual index after the operator is instantiated, not the index in the prototype definition.|

## Return Value

Returns a **StorageShape** structure, which represents the storage shape of the output shape.

## Constraints

When using it, ensure that you do not modify the returned **StorageShape** or attempt to release it.

## Example

```cpp
const gert::StorageShape* GetOutputShape(ExeResGenerationContext* context) {
  int64_t index = 9;
  const gert::StorageShape* shape = context->GetOutputShape(index);
  ...
}
```
