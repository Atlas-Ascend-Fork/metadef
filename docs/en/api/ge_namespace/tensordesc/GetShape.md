# GetShape

<!-- md-trans-meta sourceCommit=c6832a754f6a6db91b763658894682e3ad582204 translatedAt=2026-12-07T06:19:44.582Z pushedAt=2026-12-16T06:37:25.776Z nl=2 -->

## Function

Obtains the Shape of the tensor described by TensorDesc.

## Prototype

```cpp
Shape GetShape() const
```

## Parameters

None

## Return Value

[Shape](../shape/Shape.md) type, which is the Shape described by TensorDesc.

## Exception Handling

None

## Constraints

The returned `Shape` object shares the underlying dimension information with the shape stored in `TensorDesc`. Calling `Shape::SetDim()` on the returned object modifies the shape in `TensorDesc`.

To modify the shape independently, assuming `desc` is an existing `TensorDesc`, construct a new `Shape` object based on the dimension values:

```cpp
ge::Shape shape(desc.GetShape().GetDims());
shape.SetDim(0, 7);  // Does not modify the shape in desc.
```
