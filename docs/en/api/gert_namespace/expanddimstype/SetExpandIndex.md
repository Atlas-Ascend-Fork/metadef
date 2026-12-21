# SetExpandIndex

<!-- md-trans-meta sourceCommit=1f02668a8241fcd61d65d288cbd1661b31695d36 translatedAt=2026-12-07T06:28:28.594Z pushedAt=2026-12-16T06:37:25.805Z nl=2 -->

## Function

Sets the **index**-th axis as an expanded dimension axis.

## Function Prototype

```cpp
void SetExpandIndex(const AxisIndex index)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|The **index**-th axis is an expanded dimension axis. **using AxisIndex = uint64_t;**|

## Return Value

None

## Constraints

The valid range of **index** is [0, **kMaxExpandSize**), where **kMaxExpandSize** is **56**. The caller must ensure that **index** is within the valid range.

## Example

```cpp
ExpandDimsType type1("1001");
type1.SetExpandIndex(1); // Dimension expansion rule mask_=1101.
```
