# GetRequiredInputOffset

<!-- md-trans-meta sourceCommit=486bd0bb007b0fdafac823743f5280d036c143a0 translatedAt=2026-12-07T06:59:10.934Z pushedAt=2026-12-16T06:37:25.877Z nl=2 -->

## Function

Obtains the offset of the corresponding required input tensor based on the input index in the operator prototype definition.

> [!NOTE] Note
> This is a reserved API for future functionality and is not supported in the current version.

## Function Prototype

```cpp
int64_t GetRequiredInputOffset(const size_t ir_index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|ir_index|Input|Index of the required input in the operator IR prototype definition, starting from 0.|

## Return Value

Offset of the input tensor specified by **ir\_index**. If the input **ir\_index** is invalid, the input is not instantiated, or the tensor does not carry non-contiguous description information, **-1** is returned.

## Constraints

None

## Example

```cpp
ge::graphStatus TilingForMul(TilingContext *context) {
  auto required_input_offset_0 = context->GetRequiredInputOffset(0);
  ...
}
```
