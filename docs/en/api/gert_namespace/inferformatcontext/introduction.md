# Introduction

<!-- md-trans-meta sourceCommit=bcd7e0312066d760612e7021acabb48957646e3d translatedAt=2026-12-07T06:30:06.992Z pushedAt=2026-12-16T06:37:25.809Z nl=2 -->

**InferFormatContext** inherits from **ExtendedKernelContext** and is a context class used for format inference. The main purpose of this class is to provide the necessary input/output format, input/output shape, and input tensor access APIs during the process of inferring the output format of an operator. **InferFormatContext** is the input parameter of the format inference function. For details about the format inference function, see [InferFormat](../opimplregisterv2/InferFormat.md).

The inheritance relationship of **InferFormatContext** is as follows:

![inferformat_context](../../figures/inferformat_context.png)

## Header File to Include

```cpp
#include <infer_format_context.h>
```
