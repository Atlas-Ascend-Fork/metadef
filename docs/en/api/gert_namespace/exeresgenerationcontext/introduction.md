# Introduction

<!-- md-trans-meta sourceCommit=bcd7e0312066d760612e7021acabb48957646e3d translatedAt=2026-12-07T06:28:04.360Z pushedAt=2026-12-16T06:37:25.802Z nl=2 -->

**ExeResGenerationContext** is inherited from **ExtendedKernelContext** and is a context class for generating execution resources. It is mainly used to generate or configure various resources required for execution before an operator is executed, including memory, asynchronous execution streams, synchronization resources, operator attributes, and shape information of input and output tensors.

The inheritance relationship of **ExeResGenerationContext** is as follows:

![exe_res_generation_context](../../figures/exe_res_generation_context.png)

## Header Files to Include

```cpp
#include "exe_graph/runtime/exe_res_generation_context.h"
```
