# CreateFollowing

<!-- md-trans-meta sourceCommit=1f02668a8241fcd61d65d288cbd1661b31695d36 translatedAt=2026-12-07T06:55:54.819Z pushedAt=2026-12-16T06:37:25.870Z nl=2 -->

## Function

Creates a tensor of a specified data type and size, with its data laid out contiguously after the **TensorV2** object.

## Function Prototype

- Creates a tensor by passing the number of elements and the data type.

  ```cpp
  static std::unique_ptr<uint8_t[]> CreateFollowing(const int64_t shape_size, const ge::DataType dt, size_t &total_size)
  ```

- Creates a tensor by passing the data type and the tensor length.

  ```cpp
  static std::unique_ptr<uint8_t[]> CreateFollowing(const ge::DataType dt, const size_t tensor_size, size_t &total_size)
  ```

## Parameters

**Table 1**  Parameter description (creating a tensor by passing the number of elements and the data type)

|Parameter|Input/Output|Description|
|--|--|--|
|shape_size|Input|Number of elements.|
|dt|Input|Data type, which is of the **DataType** type.|
|total_size|Output|Length of the created tensor in memory, including the length of the tensor object and the length of the tensor data.|

**Table 2**  Parameter description (creating a tensor by passing the data type and the tensor length)

|Parameter|Input/Output|Description|
|--|--|--|
|dt|Input|Data type, which is of the **DataType** type.|
|tensor_size|Input|Length of the tensor data, in bytes.|
|total_size|Output|Length of the created tensor in memory, in bytes. Unlike the **tensor_size** parameter, **total_size** includes the length of the tensor object and the length of the tensor data.|

## Return Value

A buffer holder of the `std::unique_ptr<uint8_t[]>` type that owns the contiguous memory buffer where the created tensor resides. The **TensorV2** object is located at the start of the buffer, and the tensor data is contiguously arranged after the object. The caller needs to obtain the buffer address through the holder's **get()** and cast it to a **TensorV2** pointer for use. The object and the data area remain valid within the lifetime of the holder.

## Constraints

None

## Example

```cpp
size_t total_size;
auto tensor_holder = TensorV2::CreateFollowing(32, ge::DataType::DT_INT8, total_size);
```
