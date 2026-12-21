# gert\_TilingContextBuilder\_SetSimtGridDim

<!-- md-trans-meta sourceCommit=d9ab5fe0aca34ea8acc6ea6c0ec52a4c2727be89 translatedAt=2026-12-07T06:14:00.314Z pushedAt=2026-12-16T06:37:25.766Z nl=2 -->

## Function

Sets the SIMT Grid dimension when constructing a **TilingContext** with **OpTilingContextBuilder**, equivalent to **OpTilingContextBuilder::SimtGridDim**. This API is a weak-symbol bridge API declared with C linkage (extern "C"), but its parameter `grid_dim` is of the C++ type `gert::Dim3`. Therefore, it can only be called from C++ code and is not a pure C API that can be called directly from C source code.

## Function Prototype

```cpp
uint32_t __attribute__((weak)) gert_TilingContextBuilder_SetSimtGridDim(void *builder, const gert::Dim3 *grid_dim)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|builder|Input|Pointer to **OpTilingContextBuilder**.|
|grid_dim|Input|SIMT grid dimension.|

## Return Value

Status code. **0** indicates success.

## Constraints

None

## Example

```cpp
// C++ example: The prototype of this API uses gert::Dim3.
OpTilingContextBuilder ctx_builder;
gert::Dim3 grid_dim(4, 5);
auto ret = gert_TilingContextBuilder_SetSimtGridDim(reinterpret_cast<void *>(&ctx_builder), &grid_dim);
```
