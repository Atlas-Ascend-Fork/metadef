# GetShapeSize

<!-- md-trans-meta sourceCommit=cc9fb800aace0c675ee84c49c52230663f579fca translatedAt=2026-12-07T06:18:47.398Z pushedAt=2026-12-16T06:37:25.774Z nl=2 -->

## Function

Obtains the product of all dims in a Shape.

## Prototype

```cpp
int64_t GetShapeSize() const
```

## Parameters

None

## Return Value
Returns the product of all dimensions of the shape. Special cases are as follows:

- If the dimension value contains `-1` (`ge::UNKNOWN_DIM`) or `-2` (`ge::UNKNOWN_DIM_NUM`), `-1` is returned, indicating that the shape is unknown.
- If the dimension value contains `0`, `0` is returned, indicating an empty tensor.
- If the number of dimensions is `0`, `0` is returned, indicating a scalar.
- If the product of dimensions overflows `int64_t`, `0` is returned.
- In other cases, the product of the dimension values is returned.

## Exception Handling

None

## Constraints

None
