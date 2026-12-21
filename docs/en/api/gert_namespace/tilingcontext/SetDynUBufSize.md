# SetDynUBufSize

<!-- md-trans-meta sourceCommit=f2b153718688cfad9626f782355df92243963a01 translatedAt=2026-12-07T07:01:47.322Z pushedAt=2026-12-16T06:37:25.883Z nl=2 -->

## Function

Sets the size of the Dynamic Unified Buffer to be used for a SIMT operator. If not set, the default value is **0**, meaning that the operator does not need to use the Dynamic Unified Buffer.

## Function Prototype

```cpp
ge::graphStatus SetDynUBufSize(const uint32_t dyn_ubuf_size)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|dyn_ubuf_size|Input|Size of the Dynamic Unified Buffer.|

## Return Value

Returns **ge::GRAPH\_SUCCESS** on success.

For the definition of **graphStatus**, see [ge::graphStatus](../../ge_namespace/ge-graphStatus.md).

## Constraints

None

## Example

```cpp
ge::graphStatus Tiling4XXX(TilingContext* context) {
    // ...
    auto ret = context->SetDynUBufSize(1024 * 128);
}
```
