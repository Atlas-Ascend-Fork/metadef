# GetShapeSize

<!-- md-trans-meta sourceCommit=3ee3c53b1682c83373a73099ae44124bd4b65bdc translatedAt=2026-12-07T06:46:14.302Z pushedAt=2026-12-16T06:37:25.848Z nl=2 -->

## Function

Obtains the product of the sizes of all dimensions in a shape.

## Function Prototype

```cpp
int64_t GetShapeSize() const
```

## Parameters

None

## Return Value

Returns the cumulative product of all dimension sizes. If multiplication overflow occurs during the computation, returns `kInvalidDimValue` (`INT64_MIN`).

## Constraints

None
