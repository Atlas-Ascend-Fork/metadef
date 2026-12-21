# SetAicpuNumBlocks

<!-- md-trans-meta sourceCommit=88053ee2ad310cd1c12d9c205a61162fca788ff3 translatedAt=2026-12-07T07:00:58.606Z pushedAt=2026-12-16T06:37:25.883Z nl=2 -->

## Function

Sets the number of AI CPU cores that can be scheduled.

When using the **BatchWrite** API of the HCCL advanced API, you can achieve better performance by properly setting the number of AI CPU cores.

For details about the **BatchWrite** API, see "SIMD API > High-Level APIs > HCCL Communication" in [Ascend C API Reference](https://gitcode.com/cann/asc-devkit/blob/9.3.0/docs/en/api/README.md).

## Function Prototype

```cpp
ge::graphStatus SetAicpuNumBlocks(uint32_t num_blocks)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|num_blocks|Input|Number of AI CPU cores that can be scheduled.|

## Return Value

Returns **ge::GRAPH\_SUCCESS** on success.

For the definition of **graphStatus**, see [ge::graphStatus](../../ge_namespace/ge-graphStatus.md).

## Constraints

None

## Example

```cpp
ge::graphStatus Tiling4XXX(TilingContext* context) {
  auto ret = context->SetAicpuNumBlocks(5U);
  // ...
}
```
