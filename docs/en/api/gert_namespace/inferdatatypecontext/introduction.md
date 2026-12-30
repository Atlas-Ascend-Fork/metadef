# Introduction

<!-- md-trans-meta sourceCommit=ea046bd50b7a6b8b6ef9ddbedb3c55664c72b8ae translatedAt=2026-10-09T03:03:56.336Z pushedAt=2026-10-15T03:48:04.896Z -->

**InferDataTypeContext** is derived from **ExtendedKernelContext** and is a context class used for data type (**DataType**) inference. Its main purpose is to provide APIs for obtaining input and output data types during operator data type inference, and to support setting the output data type.

The inheritance diagram of **InferDataTypeContext** is as follows:

![inferdatatype_context](../../figures/inferdatatype_context.png)

## Header File to Include

```cpp
#include <exe_graph/runtime/infer_datatype_context.h>
```
