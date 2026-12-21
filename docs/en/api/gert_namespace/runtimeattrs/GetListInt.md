# GetListInt

<!-- md-trans-meta sourceCommit=1f02668a8241fcd61d65d288cbd1661b31695d36 translatedAt=2026-12-07T06:45:04.217Z pushedAt=2026-12-16T06:37:25.844Z nl=2 -->

## Function

Obtains the attribute value of the **list int** type.

## Function Prototype

```cpp
const TypedContinuousVector<int64_t> *GetListInt(const size_t index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Index of the attribute in the IR prototype definition and in the **OP_IMPL** registration.|

## Return Value

Pointer to the attribute value. Returns a null pointer when index\>=GetAttrNum().

For the definition of the **TypedContinuousVector** type, see [TypedContinuousVector](../typedcontinuousvector/TypedContinuousVector.md).

## Constraints

None

## Example

```cpp
const RuntimeAttrs * runtime_attrs = kernel_context->GetAttrs();
const TypedContinuousVector<int64_t> *attr0 = runtime_attrs->GetListInt(0);
```
