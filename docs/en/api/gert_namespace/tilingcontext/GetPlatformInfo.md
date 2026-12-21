# GetPlatformInfo

<!-- md-trans-meta sourceCommit=88053ee2ad310cd1c12d9c205a61162fca788ff3 translatedAt=2026-12-07T06:58:49.042Z pushedAt=2026-12-16T06:37:25.878Z nl=2 -->

## Function

Obtains the **PlatformInfos** pointer. The **PlatformInfos** class is used to manage and query hardware platform information, including core quantity, memory bandwidth, and more.

## Function Prototype

```cpp
fe::PlatFormInfos *GetPlatformInfo() const
```

## Parameters

None

## Return Value

Returns a pointer to the internal hardware platform information for **PlatformAscendC** to get the hardware platform information. If the compute node information or the corresponding input cannot be obtained, or the platform information pointer stored in the input is null, **nullptr** is returned.

For details about the **PlatformAscendC** APIs, see [Ascend C API Reference](https://gitcode.com/cann/asc-devkit/blob/9.3.0/docs/en/api/README.md).

## Constraints

None

## Example

```cpp
ge::graphStatus TilingXXX(gert::TilingContext* context) {
    auto platformInfo = context->GetPlatformInfo();
    if (platformInfo == nullptr) {
        return ge::GRAPH_FAILED;
    }
    auto ascendcPlatform = platform_ascendc::PlatformAscendC(platformInfo);
    auto coreNum = ascendcPlatform.GetCoreNum();
    // ... Design the tiling strategy based on the core count.
    context->SetBlockDim(coreNum);
    return ret;
}
```
