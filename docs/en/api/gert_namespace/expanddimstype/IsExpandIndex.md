# IsExpandIndex

<!-- md-trans-meta sourceCommit=1f02668a8241fcd61d65d288cbd1661b31695d36 translatedAt=2026-12-07T06:28:26.454Z pushedAt=2026-12-16T06:37:25.804Z nl=2 -->

## Function

Determines whether the specified index axis is an expanded dimension axis based on the expanded shape.

## Function Prototype

```cpp
bool IsExpandIndex(const AxisIndex index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Index of the specified axis.|

## Return Value

- **true** indicates that the specified axis is an expanded dimension axis.
- **false** indicates that the specified axis is an original axis.

## Constraints

The valid range of **index** is [0, **kMaxExpandSize**), where **kMaxExpandSize** is **56**. The caller must ensure that **index** is within the valid range.

## Constraints

The valid range of index is [0, kMaxExpandSize), where kMaxExpandSize is 56. The caller must ensure that index is within the valid range.

## Example

```cpp
ExpandDimsType type1("1001");
bool is_expand_index0 = type1.IsExpandIndex(0); // true
bool is_expand_index1 = type1.IsExpandIndex(1); // false
```
