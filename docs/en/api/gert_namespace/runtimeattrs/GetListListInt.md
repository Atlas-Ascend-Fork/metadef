# GetListListInt

<!-- md-trans-meta sourceCommit=1f02668a8241fcd61d65d288cbd1661b31695d36 translatedAt=2026-12-07T06:45:33.768Z pushedAt=2026-12-16T06:37:25.846Z nl=2 -->

## Function

Obtains the attribute value of the **ContinuousVectorVector \*** type, that is, a two-dimensional array in which each element is of the **int** type.

## Function Prototype

```cpp
const ContinuousVectorVector *GetListListInt(const size_t index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Index of the attribute in the IR prototype definition.|

## Return Value

Pointer to the attribute value. Returns a null pointer when index\>=GetAttrNum().

For the definition of the **ContinuousVectorVector** type, see [ContinuousVectorVector](../continuousvectorvector/ContinuousVectorVector.md).

## Constraints

None

## Example

```cpp
// Assume that in the IR prototype definition of an operator, the value of the first attribute is a two-dimensional int array.
const RuntimeAttrs * runtime_attrs = kernel_context->GetAttrs();
const ContinuousVectorVector *attr0 = runtime_attrs->GetListListInt(0);
```
