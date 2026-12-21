# SymbolShape Constructor

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:49:26.130Z pushedAt=2026-12-16T06:37:25.855Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

**SymbolShape** constructor and assignment operator.

## Prototype

- Constructs a symbol shape by default, with an empty dimension list and a dimension of 0.

  ```cpp
  SymbolShape() = default
  ```

- Constructs a symbol shape from a dimension expression list.

  ```cpp
  SymbolShape(const std::initializer_list<ge::Expression> &args)
  ```

- Default-implemented copy construction, copy assignment, move construction, and move assignment.

  ```cpp
  SymbolShape(const SymbolShape &other) = default
  SymbolShape &operator=(const SymbolShape &other) = default
  SymbolShape(SymbolShape &&other) = default
  SymbolShape &operator=(SymbolShape &&other) = default
  ```

## Parameters

| Parameter | Input/Output | Description |
|--|--|--|
| args | Input | Symbol expression list of each dimension, with elements of the `ge::Expression` type. |
| other | Input | Source **SymbolShape** object. |

## Return Value

Returns the **SymbolShape** object after construction or assignment. The assignment operator returns a `*this` reference.

## Constraints

None

## Example

```cpp
ge::Symbol s0("s0");
gert::SymbolShape shape({s0, ge::Symbol(16)});
```
