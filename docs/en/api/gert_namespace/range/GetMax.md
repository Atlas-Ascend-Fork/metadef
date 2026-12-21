# GetMax

<!-- md-trans-meta sourceCommit=6d5ed693deb44a0df40f32642d6cacb3e368ee50 translatedAt=2026-12-07T06:42:37.771Z pushedAt=2026-12-16T06:37:25.839Z nl=2 -->

## Function

Obtains the pointer to the largest **T** object.

## Function Prototype

```cpp
const T *GetMax() const
T *GetMax()
```

## Parameters

None

## Return Value

Returns the pointer to the largest **T** object.

## Constraints

None

## Example

```cpp
int min = -1;
int max = 1024;
gert::Range<int> range(&min, &max);

auto ret = range.GetMax(); // The ret pointer points to max.
```
