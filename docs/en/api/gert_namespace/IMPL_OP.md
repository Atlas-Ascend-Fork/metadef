# IMPL\_OP

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T07:05:31.717Z pushedAt=2026-12-16T06:37:25.893Z nl=2 -->

## Supported Products

Supported on all chips.

## Header File

\#include <register/op_impl_registry.h\>

## Description

Defines a global `static gert::OpImplRegisterV2` object and completes its construction, thereby registering the `Host`-side implementation of the `op_type` operator (such as shape/datatype/range/symbol inference, Tiling, TilingParse, operator execution, and private attributes) with the framework.

## Function Prototype

```c++
IMPL_OP(op_type) IMPL_OP_COUNTER_NUMBER(op_type, op_impl_register_##op_type, __COUNTER__)
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| op_type | Input | Name of the operator type to register. The macro stringifies it with `#op_type` and concatenates variable names with `##`, so it cannot be a string literal, a macro expression, or a qualified name containing `::`. It must be exactly the same as the `op type` used in operator prototype registration (such as **REG_OP**/**OP_ADD**). |

## Return Value

None

## Constraints

None
