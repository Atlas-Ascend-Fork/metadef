# Introduction

<!-- md-trans-meta sourceCommit=bcd7e0312066d760612e7021acabb48957646e3d translatedAt=2026-12-07T06:32:09.720Z pushedAt=2026-12-16T06:37:25.817Z nl=2 -->

**InferShapeRangeContext** inherits from **ExtendedKernelContext** and is mainly used to obtain the input and output **ShapeRange** and the input **TensorRange** of an operator. **ShapeRange** and **TensorRange** are specialization types of the **Range<T\>** template, recording the upper and lower bounds of the operator's shape and tensor values. For some operators (for example, the **NonZero** operator), the specific output shape cannot be inferred during shape inference, and only the maximum shape can be estimated through the **ShapeRange** information.

The inheritance relationship of **InferShapeRangeContext** is as follows:

![infershaperange_context](../../figures/infershaperange_context.png)

## Header File to Include

```cpp
#include <infer_shape_range_context.h>
```
