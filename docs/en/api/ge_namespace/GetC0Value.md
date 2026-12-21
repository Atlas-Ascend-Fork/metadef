# GetC0Value

<!-- md-trans-meta sourceCommit=4894df3dae74ad2bf9ba4c5dd9a6442a51e16548 translatedAt=2026-12-07T06:22:41.241Z pushedAt=2026-12-16T06:37:25.783Z nl=2 -->

## Function

Parses the C0 format information from the actual format.

## Function Prototype

```cpp
inline int64_t GetC0Value(int32_t format)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|format|Input|Actual format (4 bytes in size, where the high 4 bits of byte 1 are a reserved field, the low 4 bits are the C0 format, bytes 2-3 are the sub-format information, and byte 4 is the main format information).|

## Return Value

- If the C0 format is included, extract the encoded field value `x` and return the corresponding C0 value `2^(x-1)`; for example, a field value of `5` returns `16`.
- Returns **-1** if the C0 format is not included.

## Exception Handling

None

## Constraints

When setting the actual format, the C0 format field value `x` in the low four bits of the first byte ranges from 1 to 15; `GetC0Value` returns `2^(x-1)`. If the C0 format is not set, **-1** is returned.
