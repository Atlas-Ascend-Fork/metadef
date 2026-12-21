# GetFormatName

<!-- md-trans-meta sourceCommit=a6486802a006aba89cd4e4cd937ac5c416887d6e translatedAt=2026-12-07T06:22:37.759Z pushedAt=2026-12-16T06:37:25.781Z nl=2 -->

## Function

Obtains the string description of **Format** based on the input **Format** type.

## Function Prototype

```cpp
const char_t *GetFormatName(Format format)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|**format**|Input|**Format** enumeration value.|

## Return Value

The string description corresponding to the format. For an unrecognized format or a value greater than or equal to `FORMAT_END`, returns `"UNKNOWN"`; the function never returns `nullptr`.

## Exception Handling

None

## Constraints

The returned string cannot be modified.
