# Introduction

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:39:55.823Z pushedAt=2026-12-16T06:37:25.831Z nl=2 -->

**OpImplRegisterV2** is an operator implementation registration utility class used for custom operator development. It supports the following features:

- Registers the shape inference, data type inference, range inference, and symbol inference implementations of the registered operator.
- Registers the Tiling computation implementation of an operator.
- Registers the attribute information of an operator.
- Specifies the input indexes that the shape inference and Tiling computation depend on.

During custom operator development, this class is used indirectly when users register an operator prototype based on **OP\_ADD**.

## Header File to Include

```cpp
#include "register/op_impl_registry.h"
```
