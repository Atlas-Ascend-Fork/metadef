# Find

<!-- md-trans-meta sourceCommit=dac7cc22a54d106d980b6bf88e7e44666dd69e43 translatedAt=2026-12-07T06:13:55.698Z pushedAt=2026-12-16T06:37:25.764Z nl=2 -->

## Function

Finds the position of a substring in the current string.

## Function Prototype

```cpp
size_t Find(const AscendString &ascend_string) const
```

## Constraints

None

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|ascend_string|Input|Substring to find.|

## Return Value

Returns the starting position of the substring if found; otherwise, returns `std::string::npos`. When a default-constructed `AscendString` object is involved in the search, `std::string::npos` is also returned.
