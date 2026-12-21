# Introduction

<!-- md-trans-meta sourceCommit=bcd7e0312066d760612e7021acabb48957646e3d translatedAt=2026-12-07T07:00:18.295Z pushedAt=2026-12-16T06:37:25.880Z nl=2 -->

**TilingContext** inherits from **ExtendedKernelContext** and is the context class used for operator tiling computation. It provides APIs for obtaining operator compilation information (**CompileInfo**), input/output shapes, input tensor values, and accessing operator tiling-related parameters. In operator tiling implementation, you can use this class to obtain the parameters on which tiling computation depends, and then save the tiling results (for example, **TilingKey** and **TilingData**) to the context for subsequent use during operator execution.

The inheritance diagram of **TilingContext** is as follows:

![tilingcontext](../../figures/tilingcontext.png)

## Header File to Include

```cpp
#include <tiling_context.h>
```
