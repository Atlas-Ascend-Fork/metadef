# GetDynamicInputOffset

<!-- md-trans-meta sourceCommit=6d64e3ca66985853f5657afeb8cbcc2e20a3e094 translatedAt=2026-12-07T06:56:46.280Z pushedAt=2026-12-16T06:37:25.871Z nl=2 -->

## Function

Obtains the offset of the corresponding dynamic input tensor based on the input index in the operator prototype definition.

> [!NOTE] Note
> This is a reserved API kept for future functionality and is not supported in the current version.

## Function Prototype

```cpp
int64_t GetDynamicInputOffset(const size_t ir_index, const size_t relative_index) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|ir_index|Input|Input index in the operator IR prototype definition, counted from 0.|
|relative_index|Input|Relative index after this input is instantiated. For example, if a **DYNAMIC_INPUT** is instantiated into three inputs, the valid range of **relative_index** is [0, 2].|

## Return Value

Offset information of the specified input tensor. If **ir\_index** or **relative\_index** is invalid or the tensor does not carry non-contiguous description information, **-1** is returned.

## Constraints

None

## Example

```cpp
ge::graphStatus TilingForMul(TilingContext *context) {
  auto dynamic_input_offset_0 = context->GetDynamicInputOffset(0, 0);
  ...
}
```
