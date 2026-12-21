# Introduction

<!-- md-trans-meta sourceCommit=bcd7e0312066d760612e7021acabb48957646e3d translatedAt=2026-12-07T06:41:40.199Z pushedAt=2026-12-16T06:37:25.835Z nl=2 -->

Used to build a general **KernelContext** object, which serves as the input context for the actual execution phase of the operator host implementation.

The inheritance diagram of **OpKernelContextBuilder** is as follows:

![opkernel_context_builder](../../figures/opkernel_context_builder.png)

> [!NOTE] Note
> This class inherits from the **OpContextBuilderBase** class. Before calling **Build** to construct the **ContextHolder** object, you need to call the **OpType**, **OpName**, **IONum** or **IOInstanceNum**, and **AppendAttr** APIs of **OpContextBuilderBase** to set the operator type, name, number of inputs and outputs, and operator attributes, respectively.

## Header File to Include

```cpp
#include "base/context_builder/op_kernel_run_context_builder.h"
```
