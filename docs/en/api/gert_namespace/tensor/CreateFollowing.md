# CreateFollowing

<!-- md-trans-meta sourceCommit=1f02668a8241fcd61d65d288cbd1661b31695d36 translatedAt=2026-12-07T06:53:50.129Z pushedAt=2026-12-16T06:37:25.863Z nl=2 -->

## Function

Creates a **Tensor** with a specified data type and size, with its data laid out contiguously after the **Tensor** object.

## Function Prototype

- Creates a **Tensor** by passing the number of elements and the data type.

  ```cpp
  static std::unique_ptr<uint8_t[]> CreateFollowing(const int64_t shape_size, const ge::DataType dt, size_t &total_size)
  ```

- Creates a **Tensor** by passing the data type and the tensor length.

  ```cpp
  static std::unique_ptr<uint8_t[]> CreateFollowing(const ge::DataType dt, const size_t tensor_size, size_t &total_size)
  ```

## Parameters

**Table 1** Parameter description (creating a tensor by passing the number of elements and the data type)

|Parameter|Input/Output|Description|
|--|--|--|
|shape_size|Input|Number of elements.|
|dt|Input|Data type, of the **DataType** type.|
|total_size|Output|Length of the created tensor in memory, including the length of the tensor object and the length of the tensor data.|

**Table 2** Parameter description (creating a tensor by passing the data type and the tensor length)

|Parameter|Input/Output|Description|
|--|--|--|
|dt|Input|Data type, of the **DataType** type.|
|tensor_size|Input|Length of the tensor data, in bytes.|
|total_size|Output|Length of the created tensor in memory. Unlike the **tensor_size** parameter, **total_size** includes the length of the tensor object and the length of the tensor data, in bytes.|

## Return Value

A buffer holder of the `std::unique_ptr<uint8_t[]>` type that owns the contiguous memory buffer where the created tensor resides. The tensor object is located at the start of the buffer, and the tensor data is contiguously arranged after the object. The caller needs to obtain the buffer address through the holder's `get()` and cast it to a tensor pointer for use. The object and data area remain valid throughout the holder's lifetime.

## Constraints

None

## Example

```cpp
size_t total_size;
auto tensor_holder = Tensor::CreateFollowing(shape_size, tensor_desc.GetDataType(), total_size);
```
