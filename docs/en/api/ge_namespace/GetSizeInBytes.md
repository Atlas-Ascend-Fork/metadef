# GetSizeInBytes

<!-- md-trans-meta sourceCommit=aa5885e20086de6b1e2ff52fd05913b38f8b4ef6 translatedAt=2026-12-07T06:22:51.573Z pushedAt=2026-12-16T06:37:25.785Z nl=2 -->

## Function

Based on the passed-in **element\_count** and **data\_type**, obtains the total memory size occupied by **element\_count** elements of the **data\_type**. For data types stored by bit, the calculation result is rounded up to the nearest byte. For example, five bytes are returned for nine `DT_INT4` elements.

## Function Prototype

```cpp
int64_t GetSizeInBytes(int64_t element_count, DataType data_type)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|element_count|Input|Identifies how many **data_type** elements are involved.|
|data_type|Input|Data type. See **DataType**.|

## Return Value

Returns **-1** if the passed-in count is invalid, the passed-in data type is unsupported, or an integer overflow occurs when calculating the total number of bytes of the elements.

## Exception Handling

None

## Constraints

None
