# ShareFrom

<!-- md-trans-meta sourceCommit=3ae2749bbb1cf1644cd2b0afd287c13bf2a93f1d translatedAt=2026-12-07T06:55:36.607Z pushedAt=2026-12-16T06:37:25.867Z nl=2 -->

## Function

Makes the current **TensorData** object share the memory and memory management functions of another object.

When the current object has not yet shared with `other` and `other` uses a non-null management function, this API calls the `kPlusShareCount` operation of that management function to increment the shared reference. If the management function of `other` is null, only the address and metadata are shared, and no shared count callback is performed.

## Function Prototype

```cpp
ge::graphStatus ShareFrom(const TensorData &other)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|other|Input|Another **TensorData** object.|

## Return Value

Returns **ge::GRAPH\_SUCCESS** on success. If releasing the existing data of the current object fails, or if the `kPlusShareCount` operation fails, the error status of the corresponding management function is returned. When the shared count operation fails, this object does not retain the address, management function, and metadata copied from `other`.

## Constraints

When `other` uses a non-null management function, that function must support the `kPlusShareCount` operation so that `ShareFrom` can obtain the shared reference.

## Example

```cpp
auto addr = reinterpret_cast<void *>(0x10);
TensorData td1(addr, HostAddrManager, 100U, kOnHost);
TensorData td2(addr, nullptr);
td2.ShareFrom(td1);
```
