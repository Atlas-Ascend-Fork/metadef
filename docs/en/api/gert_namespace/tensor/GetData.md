# GetData

<!-- md-trans-meta sourceCommit=bca8592a0b08ba6c0e7390a9f5ff829aa5063542 translatedAt=2026-12-07T06:54:28.039Z pushedAt=2026-12-16T06:37:25.863Z nl=2 -->

## Function

Obtains the data address of a tensor.

## Function Prototype

```cpp
template<class T>  const T *GetData() const
template<class T>  auto GetData() -> T*
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|T|Input|Data type.|

## Return Value

Data address.

## Constraints

None

## Example

```cpp
float data = 0.0F;
Tensor tensor{{{1}, {1}},                         // shape
              {ge::FORMAT_ND, ge::FORMAT_ND, {}}, // format
              kOnHost,                            // placement
              ge::DT_FLOAT,                       // dt
              &data};
auto addr = tensor.GetData<float>(); // &data
```
