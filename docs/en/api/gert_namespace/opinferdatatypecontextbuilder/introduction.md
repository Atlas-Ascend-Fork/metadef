# Introduction

<!-- md-trans-meta sourceCommit=bcd7e0312066d760612e7021acabb48957646e3d translatedAt=2026-12-07T06:40:57.527Z pushedAt=2026-12-16T06:37:25.832Z nl=2 -->

**OpInferDataTypeContextBuilder** is used to build **InferDataTypeContext**. The constructed context is used as an input parameter during operator data type inference to obtain the necessary operator input and output data. After the inference is complete, the result is written back to the context.

The inheritance relationship of **OpInferDataTypeContextBuilder** is as follows:

![opinfer_datatype_context_builder](../../figures/opinfer_datatype_context_builder.png)

The usage procedure is as follows:

1. Construct a **ContextHolder**.

   Call the API of the **OpInferDataTypeContextBuilder** class, pass in information such as the input **TensorDesc** description, and call the **Build\(\)** API to construct a **ContextHolder<InferDataTypeContext\>** object.

2. Obtain the **InferDataTypeContext**.

   Obtain the **InferDataTypeContext** through the **GetContext** API of the **ContextHolder**.

3. Call the operator data type inference function **InferDataTypeKernelFunc**, pass the **InferDataTypeContext** as a function input parameter, complete the data type inference, and write the inferred output result.
4. Obtain the inferred output data type through the **GetOutputDataType** API of the **InferDataTypeContext**.
5. Release **ContextHolder** as needed. After the release, the data pointers in the **InferDataTypeContext** constructed by **Build** are all invalid.

> [!NOTE] Note
> This class inherits from the **OpContextBuilderBase** class. Before **Build** constructs the **ContextHolder** object, call the **OpType**, **OpName**, **IONum** or **IOInstanceNum**, and **AppendAttr** APIs of **OpContextBuilderBase** to set the operator type, name, number of inputs and outputs, and operator attributes, respectively.

## Header File to Include

```cpp
#include "base/context_builder/op_infer_datatype_context_builder.h"
```
