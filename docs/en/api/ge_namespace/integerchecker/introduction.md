# Introduction

<!-- md-trans-meta sourceCommit=136a34d67351bb12b7f7661592e298811d66e524 translatedAt=2026-12-07T06:14:26.488Z pushedAt=2026-12-16T06:37:25.765Z nl=2 -->

**IntegerChecker** is a template class with the template parameter **T**, used to check whether an integer is within the valid range of the specified data type **T**.

## Header Files to Include

```cpp
#include <utils/extern_math_util.h>
```

## Public Member Functions

```cpp
template<typename T>
class IntegerChecker {
 public:
  template<typename T1>
  static bool Compat(const T1 v) {
  // Specific implementation.
  }
};
```
