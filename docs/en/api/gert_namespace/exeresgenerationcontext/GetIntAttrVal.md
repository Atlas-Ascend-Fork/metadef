# GetIntAttrVal

<!-- md-trans-meta sourceCommit=baaee8eba77d90d569822237dca0167eebf83b12 translatedAt=2026-12-07T06:28:01.944Z pushedAt=2026-12-16T06:37:25.801Z nl=2 -->

## Function

Obtains the integer-type attribute value of an operator.

## Function Prototype

```cpp
bool GetIntAttrVal(const char *attr_name, int64_t &val) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|attr_name|Input|Attribute name.|
|val|Output|Receives the obtained integer value.|

## Return Value

Returns whether the attribute is successfully obtained.

## Constraints

None

## Example

```cpp
bool GetIntAttrVal(ExeResGenerationContext* context) {
  std::string attr_name = "";
  int64_t val;
  auto result = context->GetIntAttrVal(attr_name.c_str(),val);
  // ...
}
```
