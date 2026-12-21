# GetOriginDataType

<!-- md-trans-meta sourceCommit=8fc1b9809483ebe179ca54254378d73b8d7a4f8e translatedAt=2026-12-07T06:19:09.046Z pushedAt=2026-12-16T06:37:25.775Z nl=2 -->

## Function

Obtains the original **DataType** of the tensor in **TensorDesc**.

## Function Prototype

```cpp
DataType GetOriginDataType() const
```

## Parameters

None

## Return Value

[DataType](../DataType.md), the original data type of the tensor described by TensorDesc. Returns `DT_UNDEFINED` if the original data type is not set.

## Exception Handling

Because the returned **DataType** information is a value copy, modifying the returned **DataType** information does not affect the existing **DataType** information in **TensorDesc**.

## Constraints

None
