# Add

<!-- md-trans-meta sourceCommit=4c9cce07e54ae53b6f737125d949154be1178dc8 translatedAt=2026-12-07T06:26:50.512Z pushedAt=2026-12-16T06:37:25.798Z nl=2 -->

## Function

Adds a **ContinuousVector** element, where the capacity of the newly added **ContinuousVector** element is **inner\_vector\_capacity**.

## Function Prototype

```cpp
template<typename T> ContinuousVector *Add(size_t inner_vector_capacity)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|inner_vector_capacity|Input|Capacity of the newly added **ContinuousVector** element.|

## Return Value

Returns the first address of the newly added **ContinuousVector** element. Returns `nullptr` if the capacity is full or an integer overflow occurs when computing the inner vector length; callers should check the return value before accessing the newly added element.

## Constraints

The number of newly added elements cannot exceed the capacity set during initialization; no more elements can be added after the capacity is exhausted.

## Example

```cpp
// Create a ContinuousVectorVector object cvv.
...
// Add an element.
size_t inner_vector_capacity = 2;
auto cv = cvv->Add<float>(inner_vector_capacity);
```
