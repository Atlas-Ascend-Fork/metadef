# Get

<!-- md-trans-meta sourceCommit=c22285a724679388a5fab139a7c4b894f3c0a987 translatedAt=2026-12-07T06:27:02.379Z pushedAt=2026-12-16T06:37:25.799Z nl=2 -->

## Function

Obtains the first address of the element at **index**.

## Function Prototype

```cpp
const ContinuousVector *Get(const size_t index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Element **index**.|

## Return Value

First address of the element at **index**.

## Constraints

None

## Example

```cpp
// Create a ContinuousVectorVector object cvv.
...
// Add elements.
...
auto cv = cvv->Add<int32_t>(inner_vector_capacity);
...
// Obtain the first address of the element at index 0.
auto cv1 = cvv->Get(0U);
```
