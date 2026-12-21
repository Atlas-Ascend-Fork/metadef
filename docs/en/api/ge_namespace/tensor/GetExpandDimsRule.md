# GetExpandDimsRule

<!-- md-trans-meta sourceCommit=101bb2c225a23de94d217ff54d2d9826fc54ba92 translatedAt=2026-12-07T06:19:08.297Z pushedAt=2026-12-16T06:37:25.775Z nl=2 -->

## Function

Obtains the **expand_dims_rule** of a tensor.

## Function Prototype

```cpp
graphStatus GetExpandDimsRule(AscendString &expand_dims_rule) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|expand_dims_rule|Output|Obtained expand_dims_rule dimension expansion rule, represented as a string. |

## Return Value

**graphStatus** type: Returns **GRAPH\_SUCCESS** on success; otherwise, returns **GRAPH\_FAILED**.

## Exception Handling

None

## Constraints

None
