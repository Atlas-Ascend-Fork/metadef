# GetSize

<!-- md-trans-meta sourceCommit=3ee5c3e8696b1e9c9da491bb7b74ff0a7dd54321 translatedAt=2026-12-07T06:27:08.211Z pushedAt=2026-12-16T06:37:25.800Z nl=2 -->

## Function

Obtains the actual number of elements currently stored.

## Function Prototype

```cpp
size_t GetSize() const
```

## Parameters

None

## Return Value

Actual number of elements currently stored.

## Constraints

None

## Example

```cpp
// Create a ContinuousVectorVector object cvv.
...
// Add elements.
...
auto cv = cvv->Add<size_t>(inner_vector_capacity);
...
// Obtain the actual number of elements currently stored.
auto size = cvv->GetSize();
```
