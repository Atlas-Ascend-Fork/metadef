# operator==

<!-- md-trans-meta sourceCommit=48c185c98aba5683044f36bdbb5561f1398665dd translatedAt=2026-12-07T06:43:28.890Z pushedAt=2026-12-16T06:37:25.842Z nl=2 -->

## Function

Determines whether this range is equal to another range object. Two ranges are equal if the addresses of both endpoints are the same, or if the values of the upper and lower bounds are the same. If either endpoint is a null pointer, the two ranges are not equal unless the addresses of both endpoints are exactly the same (for example, two default-constructed ranges), and the null pointer is not dereferenced.

## Function Prototype

```cpp
bool operator==(const Range<T>&rht) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|rht|Input|Another range object.|

## Return Value

**true**: equal; **false**: not equal.

## Constraints

None

## Example

```cpp
int min = 0;
int max = 1024;
int max2 = 1024;
Range<int> range1(&min, &max); // The upper bound is 1024, and the lower bound is 0.
Range<int> range2(&min, &max); // The upper bound is 1024, and the lower bound is 0.
Range<int> range3(&min, &max2); // The upper bound is 1024, and the lower bound is 0.

auto ret1 = range1 == range2; // true
auto ret2 = range1 == range3; // true

Range<int> empty1; // both upper and lower bounds are nullptr
Range<int> empty2; // both upper and lower bounds are nullptr
auto ret3 = empty1 == empty2; // true, addresses of both endpoints are the same
auto ret4 = empty1 == range1; // false, a null pointer endpoint exists, does not dereference
auto ret5 = range1 == empty1; // false, reverse comparison is equally safe
```
