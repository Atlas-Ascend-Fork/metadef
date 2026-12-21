# SetOriginFormat

<!-- md-trans-meta sourceCommit=9749c1e066d9cb15d28f919c440a87f7d8b99c2f translatedAt=2026-12-07T06:23:55.999Z pushedAt=2026-12-16T06:37:25.788Z nl=2 -->

## Function

Sets the original data layout format of the tensor in **CompileTimeTensorDesc**.

## Function Prototype

```cpp
void SetOriginFormat(const ge::Format format)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|format|Input|Original data layout format information to be set. For the definition of **ge::Format**, see **Format**.|

## Return Value

None

## Constraints

None

## Example

```cpp
auto dtype_ = ge::DataType::DT_INT32;
gert::StorageFormat fmt_(ge::Format::FORMAT_NC, ge::FORMAT_NCHW, {});
gert::ExpandDimsType type_("1001");
gert::CompileTimeTensorDesc td;
td.SetDataType(dtype_);
auto dtype = td.GetDataType(); // ge::DataType::DT_INT32;
td.SetStorageFormat(fmt_.GetStorageFormat());
auto storage_fmt = td.GetStorageFormat(); // ge::FORMAT_NCHW
td.SetOriginFormat(fmt_.GetOriginFormat());
auto origin_fmt = td.GetOriginFormat(); // ge::Format::FORMAT_NC
td.SetExpandDimsType(type_);
auto type = td.GetExpandDimsType(); // type_("1001")
```
