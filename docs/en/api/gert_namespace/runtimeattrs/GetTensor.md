# GetTensor

<!-- md-trans-meta sourceCommit=1f02668a8241fcd61d65d288cbd1661b31695d36 translatedAt=2026-12-07T06:45:56.732Z pushedAt=2026-12-16T06:37:25.848Z nl=2 -->

## Function

Obtains the attribute value of the **tensor** type.

## Function Prototype

```cpp
const Tensor *GetTensor(const size_t index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|**index**|Input|Index of the attribute in the IR prototype definition and in the **OP_IMPL** registration.|

## Return Value

Returns a pointer to the attribute value. Returns a null pointer when index\>=GetAttrNum().

## Constraints

None

## Example

```cpp
const RuntimeAttrs * runtime_attrs = kernel_context->GetAttrs();
const Tensor *attr0 = runtime_attrs->GetTensor(0);
```
