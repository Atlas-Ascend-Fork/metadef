# Introduction

<!-- md-trans-meta sourceCommit=bcd7e0312066d760612e7021acabb48957646e3d translatedAt=2026-12-07T06:38:29.557Z pushedAt=2026-12-16T06:37:25.825Z nl=2 -->

**OpCheckContext** inherits from **ExtendedKernelContext** and is a context class used for operator parameter and shape validation. The core purpose of **OpCheckContext** is to validate the shapes, data types, and dimensions of input and output tensors before operator registration or execution, ensuring that the operator runs safely and correctly.

The inheritance relationship of **OpCheckContext** is as follows:

![opcheck_context](../../figures/opcheck_context.png)

## Header File to Include

```cpp
#include "exe_graph/runtime/exe_res_generation_context.h"
```
