# gert\_TilingContextBuilder\_SetDeterministicLevel

<!-- md-trans-meta sourceCommit=470864737272f131933736878bfaf307a5d67ebc translatedAt=2026-12-07T06:13:28.336Z pushedAt=2026-12-16T06:37:25.762Z nl=2 -->

## Function

Sets the deterministic computation level when constructing a **TilingContext** using **OpTilingContextBuilder**. This corresponds to the weak-symbol C API and is equivalent to [OpTilingContextBuilder::DeterministicLevel](../gert_namespace/optilingcontextbuilder/DeterministicLevel.md).

## Function Prototype

```c
uint32_t __attribute__((weak)) gert_TilingContextBuilder_SetDeterministicLevel(void *builder, int32_t deterministic_level)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|builder|Input|Pointer to **OpTilingContextBuilder**.|
|deterministic_level|Input|Deterministic computation level (**0** for non-deterministic, **1** for deterministic, **2** for strong consistency, and **3** for batch consistency).|

## Return Value

Status code. **0** indicates success.

## Constraints

None

## Example

```cpp
OpTilingContextBuilder ctx_builder;
auto ret = gert_TilingContextBuilder_SetDeterministicLevel(reinterpret_cast<void *>(&ctx_builder), 2);
```
