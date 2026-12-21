# GetValue

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:50:57.578Z pushedAt=2026-12-16T06:37:25.857Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Obtains a read-only reference to the symbol value at position `idx`.

## Prototype

```cpp
const ge::Expression &GetValue(size_t idx) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|idx|Input|Symbol value index, counted from 0.|

## Return Value

Returns a read-only `ge::Expression` reference to the symbol value at position `idx`. If there is no symbol value or `idx >= GetValueCount()`, returns a default-constructed invalid `ge::Expression` whose `IsValid()` is `false`.

## Constraints

Before reading, the caller should first use [HasValue](HasValue.md) and [GetValueCount](GetValueCount.md) to verify that a symbol value exists and that `idx` is valid.

## Example

```cpp
if (in_tensor->HasValue() && in_tensor->GetValueCount() > 0U) {
    const ge::Expression &first_val = in_tensor->GetValue(0U);
    // ...
}
```
