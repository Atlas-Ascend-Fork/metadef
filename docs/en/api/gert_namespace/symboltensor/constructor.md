# Constructor

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:50:13.993Z pushedAt=2026-12-16T06:37:25.857Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

**SymbolTensor** constructor and assignment operator.

## Prototype

- Constructs an empty **SymbolTensor** with no symbol value by default.

  ```cpp
  SymbolTensor() = default
  ```

- Constructs a **SymbolTensor** using only the primitive symbol shape, at which point `HasValue()` is `false`.

  ```cpp
  SymbolTensor(const std::initializer_list<ge::Expression> &origin_symbol_shape)
  ```

- Constructs a **SymbolTensor** using both the primitive symbol shape and a symbol value list, at which point `HasValue()` is `true`.

  ```cpp
  SymbolTensor(const std::initializer_list<ge::Expression> &origin_symbol_shape,
               const std::initializer_list<ge::Expression> &symbolic_values)
  ```

- Copy construction, copy assignment, move construction, and move assignment, where the copy operations perform a deep copy of the symbol value list.

  ```cpp
  SymbolTensor(const SymbolTensor &other)
  SymbolTensor &operator=(const SymbolTensor &other)
  SymbolTensor(SymbolTensor &&other) noexcept = default
  SymbolTensor &operator=(SymbolTensor &&other) noexcept = default
  ```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|origin_symbol_shape|Input|Dimension expression list of the primitive symbol shape.|
|symbolic_values|Input|Symbol value expression list of the tensor elements.|
|other|Input|Source **SymbolTensor** object.|

## Return Value

Returns the constructed or assigned **SymbolTensor** object. The assignment operator returns the `*this` reference.

## Constraints

None

## Example

```cpp
ge::Symbol s0("s0");
gert::SymbolTensor tensor({ge::Symbol(2)}, {s0, ge::Symbol(16)});
```
