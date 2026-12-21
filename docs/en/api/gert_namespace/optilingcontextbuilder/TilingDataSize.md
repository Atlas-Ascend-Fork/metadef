# TilingDataSize

<!-- md-trans-meta sourceCommit=860e09c9d7f72d1f36544519a3700a0a05d36ee1 translatedAt=2026-12-07T06:42:35.125Z pushedAt=2026-12-16T06:37:25.838Z nl=2 -->

## Function

Sets the size of the operator's **TilingData**. After the size is set, memory of the corresponding size is allocated to store the operator's **TilingData**. Compared with [TilingData](TilingData.md), when this API is called, the ownership of the generated **TilingData** pointer belongs to **ContextHolder**, and the caller does not need to manage the lifecycle of the **TilingData**.

Note that this API is mutually exclusive with **TilingData**. If both **TilingDataSize** and **TilingData** are called, the API called later overrides the result of the previous call, and the latest one takes effect.

## Function Prototype

```cpp
OpTilingContextBuilder &TilingDataSize(size_t tiling_data_size)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|tiling_data_size|Input|Maximum capacity of **TilingData**, in bytes.|

## Return Value

**TilingContextBuilder** object, which is used for chained calls.

## Constraints

Before calling the **Build** method, you must set **TilingData** or **TilingDataSize**; otherwise, the constructed **TilingContext** will contain undefined data.
