# HasValue

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:51:51.278Z pushedAt=2026-12-16T06:37:25.859Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Determines whether the **SymbolTensor** contains a symbol value. Returns `false` when no symbol value is set, and returns `true` when a symbol value is set, including an explicit empty value with a count of 0.

## Prototype

```cpp
bool HasValue() const
```

## Parameters

None

## Return Value

`true` indicates that a symbol value is set; `false` indicates that no symbol value is present.

## Constraints

Before reading a symbol value by calling `GetValueCount()` or `GetValue(idx)`, call this API first to determine whether a symbol value exists.

## Example

```cpp
if (in_tensor != nullptr && in_tensor->HasValue()) {
    size_t count = in_tensor->GetValueCount();
    // ...
}
```
