# SetPlacement

<!-- md-trans-meta sourceCommit=afd31b48bd8f4d8f0f11d10f2a420ff9b015f9a0 translatedAt=2026-12-07T06:55:21.263Z pushedAt=2026-12-16T06:37:25.866Z nl=2 -->

## Function

Sets the placement of a tensor.

## Function Prototype

```cpp
void SetPlacement(const TensorPlacement placement)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|placement|Input|Placement of the tensor. For the definition of the **TensorPlacement** type, see **TensorPlacement**.|

## Return Value

None

## Constraints

None

## Example

```cpp
auto addr = reinterpret_cast<void *>(0x10);
TensorData td(addr, nullptr);
td.SetPlacement(kOnHost);
```
