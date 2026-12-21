# IsConstInput

<!-- md-trans-meta sourceCommit=5dea46e9bc41c05e7692f2ec8ab097188c5c1b67 translatedAt=2026-12-07T06:28:05.299Z pushedAt=2026-12-16T06:37:25.803Z nl=2 -->

## Function

Determines whether an input tensor is constant data.

## Function Prototype

```cpp
bool IsConstInput(const ge::AscendString &name) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|name|Input|Name of the input tensor.|

## Return Value

**true** indicates that the input is a constant; **false** indicates that it is a dynamic input (such as input data and intermediate results).

## Constraints

None

## Example

```cpp
bool IsConstInput(ExeResGenerationContext *context) {
  ge::AscendString name = "XXX";
  bool status = context->IsConstInput(name);
  ...
}
```
