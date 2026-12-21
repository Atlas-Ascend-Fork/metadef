# GetStr

<!-- md-trans-meta sourceCommit=1f02668a8241fcd61d65d288cbd1661b31695d36 translatedAt=2026-12-07T06:45:50.873Z pushedAt=2026-12-16T06:37:25.847Z nl=2 -->

## Function

Obtains the attribute value of the **string** type.

## Function Prototype

```cpp
const char *GetStr(const size_t index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|index|Input|Index of the attribute in the IR prototype definition and in the **OP_IMPL** registration.|

## Return Value

Pointer to the attribute value. Returns a null pointer when index\>=GetAttrNum().

## Constraints

None

## Example

```cpp
const RuntimeAttrs * runtime_attrs = kernel_context->GetAttrs();
const char *attr0 = runtime_attrs->GetStr(0);
```
