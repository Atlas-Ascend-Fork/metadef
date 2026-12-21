# operator=

<!-- md-trans-meta sourceCommit=e3ece366e96961121330e518e7c775239ae5c080 translatedAt=2026-12-07T06:54:56.131Z pushedAt=2026-12-16T06:37:25.867Z nl=2 -->

## Function

Disables the copy assignment operator.

Uses the move assignment operator.

## Function Prototype

```cpp
TensorData& operator= (const TensorData &other)=delete
TensorData& operator= (TensorData &&other) noexcept
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|other|Input|Another **TensorData** object.|

## Return Value

Returns a reference to the current **TensorData** object, which takes over the resources of the other object.

## Constraints

None

## Example

```cpp
#include <utility>

auto addr = reinterpret_cast<void *>(0x10);
TensorData td(addr, HostAddrManager, 100U, kOnHost);
TensorData new_td;
new_td = std::move(td);
```
