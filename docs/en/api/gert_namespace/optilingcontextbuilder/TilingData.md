# TilingData

<!-- md-trans-meta sourceCommit=f9d49c3fc2601becd4224501d9d06fcfe2cb6785 translatedAt=2026-12-07T06:42:35.623Z pushedAt=2026-12-16T06:37:25.838Z nl=2 -->

## Function

Sets the **TilingData** pointer of the operator, which is used to write **TilingData** into the pointer during operator tiling computation.

## Function Prototype

```cpp
OpTilingContextBuilder &TilingData(const gert::TilingData *tiling_data, gert::Chain::Deleter deleter = nullptr)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|tiling_data|Input|**TilingData** data pointer.|
|deleter|Input|Deleter for the tiling data. If the user explicitly passes the deleter, it is called to release the tiling data when **ContextHolder** is destructed. By default, it is not passed. It is recommended to use the **TilingDataSize** API.|

## Return Value

**OpTilingContextBuilder** object, which is used for chained calls.

## Constraints

- Before calling the **Build** method, you must set **TilingData** or **TilingDataSize**; otherwise, the constructed **TilingContext** will contain undefined data.
- When no deleter is passed in, **tiling_data** is a borrowed pointer whose memory is managed by the caller. The caller must ensure that it remains valid throughout the lifetime of the **ContextHolder** and must not release the memory before the holder is destroyed.
- When a deleter is explicitly passed in, the **ContextHolder** is responsible for calling the deleter to release **tiling_data**, and the caller must not release the same object again. If **TilingData** or **TilingDataSize** is set again before **Build**, the non-null deleter associated with the old pointer is called upon replacement.
