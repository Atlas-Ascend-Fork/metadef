# GetListListFloat

<!-- md-trans-meta sourceCommit=1f02668a8241fcd61d65d288cbd1661b31695d36 translatedAt=2026-12-07T06:45:24.885Z pushedAt=2026-12-16T06:37:25.846Z nl=2 -->

## Function

Obtains the attribute value of the **ContinuousVectorVector \*** type, that is, a two-dimensional array in which each element is of the **float** type.

## Function Prototype

```cpp
const ContinuousVectorVector *GetListListFloat(const size_t index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Index of the attribute in the IR prototype definition.|

## Return Value

Pointer to the attribute value. Returns a null pointer when index\>=GetAttrNum().

## Constraints

None

## Example

```cpp
// Assume that in the IR prototype definition of an operator, the first attribute is of the two-dimensional float array type.
const RuntimeAttrs * runtime_attrs = kernel_context->GetAttrs();
const ContinuousVectorVector *attr0 = runtime_attrs->GetListListFloat(0);
```
