# Clear

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:46:39.856Z pushedAt=2026-12-16T06:37:25.850Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Clears all dimensions in **SymbolShape** and resets the dimension count to zero.

## Prototype

```cpp
void Clear()
```

## Parameters

None

## Return Value

None

## Constraints

None

## Example

```cpp
gert::SymbolShape shape({ge::Symbol(3), ge::Symbol(256)});
shape.Clear(); // GetDimNum() == 0
```
