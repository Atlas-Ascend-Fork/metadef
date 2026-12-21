# GetDynUBufSize

<!-- md-trans-meta sourceCommit=ea046bd50b7a6b8b6ef9ddbedb3c55664c72b8ae translatedAt=2026-10-09T04:36:57.669Z pushedAt=2026-10-15T03:48:05.079Z -->

## Function

Obtains the required **Dynamic Unified Buffer** size for SIMT operators.

## Function Prototype

```cpp
uint32_t GetDynUBufSize() const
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
    // ...
    const uint32_t dyn_ubuf_size = context->GetDynUBufSize();
    if (dyn_ubuf_size == std::numeric_limits<uint32_t>::max()) {
        return ge::GRAPH_FAILED;
    }
    // ...
    return ge::GRAPH_SUCCESS;
}
```
