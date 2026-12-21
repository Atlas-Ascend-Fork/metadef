# GetValueCount

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:51:06.553Z pushedAt=2026-12-16T06:37:25.858Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Obtains the count of symbol values in **SymbolTensor**; returns 0 when there is no symbol value.

## Prototype

```cpp
size_t GetValueCount() const
```

## Parameters

None

## Return Value

Returns the count of symbol values, of type `size_t`; returns 0 when there is no symbol value.

## Constraints

A return value of 0 may indicate either that there is no symbol value, that is, `HasValue()` is `false`, or that an empty value with 0 elements is explicitly set, that is, `HasValue()` is `true`. To distinguish between these cases, use [HasValue](HasValue.md).

## Example

```cpp
if (in_tensor->HasValue()) {
    for (size_t i = 0U; i < in_tensor->GetValueCount(); ++i) {
        const ge::Expression &val = in_tensor->GetValue(i);
        // ...
    }
}
```
