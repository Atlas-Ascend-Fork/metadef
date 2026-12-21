# GetDataType

<!-- md-trans-meta sourceCommit=9749c1e066d9cb15d28f919c440a87f7d8b99c2f translatedAt=2026-12-07T06:22:45.832Z pushedAt=2026-12-16T06:37:25.782Z nl=2 -->

## Function

Obtains the data type of the tensor described by **CompileTimeTensorDesc**.

## Function Prototype

```cpp
ge::DataType GetDataType() const
```

## Parameters

None

## Return Value

Returns the data type of the tensor.

For the definition of **ge::DataType**, see [DataType](../../ge_namespace/DataType.md).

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
