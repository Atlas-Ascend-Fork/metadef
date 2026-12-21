# GetMin

<!-- md-trans-meta sourceCommit=0f82035cd2a28a074affaf2f0bb16b9a056b2d2a translatedAt=2026-12-07T06:43:22.474Z pushedAt=2026-12-16T06:37:25.840Z nl=2 -->

## Function

Obtains the pointer to the smallest **T** object.

## Function Prototype

```cpp
const T *GetMin() const
T *GetMin()
```

## Parameters

None

## Return Value

When the minimum pointer is **nullptr** (for example, after a Range object is default-constructed or after **SetMin(nullptr)** is called), **nullptr** is returned; otherwise, a pointer to the minimum T object is returned.

## Constraints

None

## Example

```cpp
int min = -1;
int max = 1024;
Range<int> range(&min, &max);

auto ret = range.GetMin(); // The ret pointer points to min.
```
