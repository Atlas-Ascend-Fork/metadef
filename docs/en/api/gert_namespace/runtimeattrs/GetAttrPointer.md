# GetAttrPointer

<!-- md-trans-meta sourceCommit=1f02668a8241fcd61d65d288cbd1661b31695d36 translatedAt=2026-12-07T06:43:29.170Z pushedAt=2026-12-16T06:37:25.841Z nl=2 -->

## Function

Obtains the operator attribute at the specified index and returns a pointer to this attribute.

## Function Prototype

```cpp
template<typename T>  const T *GetAttrPointer(size_t index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|T|Specified output type|Attribute type.|
|index|Input|Index of the attribute in the IR prototype definition.|

## Return Value

Pointer to the attribute. A null pointer is returned when index\>=GetAttrNum().

## Constraints

None

## Example

```cpp
const RuntimeAttrs * runtime_attrs = kernel_context->GetAttrs();
const gert::ContinuousVector *attr0 = runtime_attrs->GetAttrPointer<gert::ContinuousVector>(0);
```
