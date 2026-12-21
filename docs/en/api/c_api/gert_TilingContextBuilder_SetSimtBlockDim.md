# gert\_TilingContextBuilder\_SetSimtBlockDim

<!-- md-trans-meta sourceCommit=d9ab5fe0aca34ea8acc6ea6c0ec52a4c2727be89 translatedAt=2026-12-07T06:13:52.345Z pushedAt=2026-12-16T06:37:25.764Z nl=2 -->

## Function

Sets the SIMT block dimension when constructing a **TilingContext** with **OpTilingContextBuilder**, equivalent to **OpTilingContextBuilder::SimtBlockDim**. This API is a weak symbol bridging API declared with C linkage (extern "C"), but its parameter `block_dim` is of the C++ type `gert::Dim3`. Therefore, it can only be called from C++ code and is not a pure C API that can be directly called from C source code.

## Function Prototype

```cpp
uint32_t __attribute__((weak)) gert_TilingContextBuilder_SetSimtBlockDim(void *builder, const gert::Dim3 *block_dim)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|**builder**|Input|Pointer to **OpTilingContextBuilder**.|
|**block_dim**|Input|SIMT block dimension.|

## Return Value

Status code. **0** indicates success.

## Constraints

None

## Example

```cpp
// C++ example: The prototype of this API uses gert::Dim3.
OpTilingContextBuilder ctx_builder;
gert::Dim3 block_dim(2, 3);
auto ret = gert_TilingContextBuilder_SetSimtBlockDim(reinterpret_cast<void *>(&ctx_builder), &block_dim);
```
