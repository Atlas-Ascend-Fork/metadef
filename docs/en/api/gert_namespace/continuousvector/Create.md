# Create

<!-- md-trans-meta sourceCommit=1f02668a8241fcd61d65d288cbd1661b31695d36 translatedAt=2026-12-07T06:26:22.549Z pushedAt=2026-12-16T06:37:25.797Z nl=2 -->

## Function

Creates a **ContinuousVector** instance. **ContinuousVector** does not support dynamic capacity expansion.

## Function Prototype

```cpp
template<typename T>  static std::unique_ptr<uint8_t[]> Create(size_t capacity, size_t &total_size)
template<typename T>  static std::unique_ptr<uint8_t[]> Create(const size_t capacity)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|T|Input|Element type contained in the instance.|
|capacity|Input|Maximum capacity of the instance.|
|total_size|Output|Total length of this instance.|

## Return Value

A buffer holder of the `std::unique_ptr<uint8_t[]>` type that owns the contiguous memory buffer where the created instance resides. The **ContinuousVector** instance is located at the start of the buffer. The caller obtains the buffer address through the holder's **get()** method and casts it to a **ContinuousVector** pointer for use. The instance remains valid within the holder's lifetime.

## Constraints

None

## Example

```cpp
size_t capacity = 100U;
auto cv_holder = ContinuousVector::Create<int64_t>(capacity); // Creates memory that can store 100 int64_t data items.
```
