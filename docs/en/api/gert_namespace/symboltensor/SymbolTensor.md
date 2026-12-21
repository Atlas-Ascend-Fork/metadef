# SymbolTensor

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:53:24.425Z pushedAt=2026-12-16T06:37:25.861Z nl=2 -->

**SymbolTensor** describes the symbolic tensor in the compile-time symbolic inference phase. It records the original format of the tensor [SymbolShape](../symbolshape/SymbolShape.md) and an optional list of symbol values of tensor elements, and provides APIs for reading and writing symbolic shapes and symbol values, and for determining whether symbol values exist. Among them, `HasValue()` distinguishes between symbol values that are not set and those that are set, including an explicit empty value with zero elements.

## Header File to Include

```cpp
#include <symbolic_types.h>
```
