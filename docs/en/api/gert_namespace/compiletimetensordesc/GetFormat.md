# GetFormat

<!-- md-trans-meta sourceCommit=9749c1e066d9cb15d28f919c440a87f7d8b99c2f translatedAt=2026-12-07T06:23:20.561Z pushedAt=2026-12-16T06:37:25.784Z nl=2 -->

## Function

Obtains the data layout format of the compile-time tensor.

## Function Prototype

```cpp
const StorageFormat &GetFormat() const
```

## Parameters

None

## Return Value

Returns the data layout format. [StorageFormat](../storageformat/StorageFormat.md) type, including the original format and storage format.

## Constraints

None

## Example

```cpp
gert::StorageFormat storageFormat(ge::Format::FORMAT_NC, ge::FORMAT_NCHW, {});
gert::CompileTimeTensorDesc compileTimeTensorDesc;
compileTimeTensorDesc.SetStorageFormat(storageFormat.GetStorageFormat());
auto storage_fmt = compileTimeTensorDesc.GetFormat(); // ge::FORMAT_NCHW
compileTimeTensorDesc.SetOriginFormat(storageFormat.GetOriginFormat());
auto origin_fmt = compileTimeTensorDesc.GetOriginFormat(); // ge::Format::FORMAT_NC
```
