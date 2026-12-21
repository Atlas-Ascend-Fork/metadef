# Introduction

<!-- md-trans-meta sourceCommit=4c4c0874010a4cf17eda16ea896b7df8735f3029 translatedAt=2026-12-07T06:31:06.591Z pushedAt=2026-12-16T06:37:25.813Z nl=2 -->

**InferShapeContext** inherits from **ExtendedKernelContext** and is a context class used for shape inference. The main purpose of this class is to provide the necessary input/output shape and input tensor access APIs during the inference of operator output shapes. For operators whose shape inference depends on input tensor values (such as Slice and Pad), this class provides APIs such as **GetInputTensor** to obtain the actual input data.

The inheritance relationship of **InferShapeContext** is as follows:

![infershape_context](../../figures/infershape_context.png)

## Header File to Include

```cpp
#include <infer_shape_context.h>
```
