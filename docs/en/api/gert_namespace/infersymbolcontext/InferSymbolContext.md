# InferSymbolContext

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:36:51.674Z pushedAt=2026-12-16T06:37:25.823Z nl=2 -->

**InferSymbolContext** inherits from **ExtendedKernelContext** and is a context class used for symbolic inference. The main purpose of this class is to provide APIs for accessing input and output symbolic shapes and symbolic tensors during the inference of operator output symbolic shapes and symbolic tensors. For operators whose inference depends on input tensor values or that need to output symbol values, this class provides APIs such as **GetInputSymbolTensor** and **GetOutputSymbolTensor**.

The inheritance relationship of **InferSymbolContext** is as follows:

![infersymbol_context](../../figures/infersymbol_context.png)

## Header File to Include

```cpp
#include <infer_symbol_context.h>
```
