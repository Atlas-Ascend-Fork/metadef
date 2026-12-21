# GetLocalMemorySize

<!-- md-trans-meta sourceCommit=ea046bd50b7a6b8b6ef9ddbedb3c55664c72b8ae translatedAt=2026-10-09T04:38:54.123Z pushedAt=2026-10-15T03:48:05.081Z -->

## Function

Obtains the required **Dynamic Unified Buffer** size for SIMT operators.

**This API is deprecated and will be removed in a later version. Use [GetDynUBufSize](GetDynUBufSize.md) to obtain the required Dynamic Unified Buffer size.**

## Function Prototype

```cpp
uint32_t GetLocalMemorySize() const
```

## Parameters

None

## Return Value

Returns the **Dynamic Unified Buffer** size. If the output slot exists and neither **SetDynUBufSize** nor **SetLocalMemorySize** has been called successfully to set it, the initial value **0** is returned. If **TilingContext** does not provide the corresponding output slot, `std::numeric_limits<uint32_t>::max()` is returned.

## Constraints

None

## Example

```cpp
ge::graphStatus Tiling4XXX(TilingContext* context) {
  const uint32_t local_memory_size = context->GetLocalMemorySize();
  if (local_memory_size == std::numeric_limits<uint32_t>::max()) {
    return ge::GRAPH_FAILED;
  }
  // ...
  return ge::GRAPH_SUCCESS;
}
```
