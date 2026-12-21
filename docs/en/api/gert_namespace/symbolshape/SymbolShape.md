# SymbolShape

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:49:49.896Z pushedAt=2026-12-16T06:37:25.855Z nl=2 -->

**SymbolShape** is used to describe the symbolic shape of a tensor during the compile-time symbolic inference stage. It stores the constant or dynamic symbolic expression of each dimension in a `ge::Expression` array, and provides APIs for reading and writing dimensions, appending dimensions, clearing dimensions, and computing the expression for the total number of elements. A dimension count of 0 indicates a scalar.

## Header File to Include

```cpp
#include <symbolic_types.h>
```
