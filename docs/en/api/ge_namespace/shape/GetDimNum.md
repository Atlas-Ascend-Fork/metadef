# GetDimNum

<!-- md-trans-meta sourceCommit=dce6e7894a43eba0fc9649e9ffb51bec31e43879 translatedAt=2026-12-07T06:18:32.527Z pushedAt=2026-12-16T06:37:25.773Z nl=2 -->

## Function

Obtains the number of valid dimensions in a shape.

## Function Prototype

```cpp
size_t GetDimNum() const
```

## Parameters

None

## Return Value

Returns the number of valid dimensions. For an unknown dimension count Shape `{-2}`, returns **0**; in this case, `GetDims().size()` is **1**. To determine whether a shape is a scalar, use `GetDims().size() == 0U` to avoid mistaking an unknown dimension count for a scalar.

## Exception Handling

None

## Constraints

None
