# Introduction

<!-- md-trans-meta sourceCommit=bcd7e0312066d760612e7021acabb48957646e3d translatedAt=2026-12-07T06:38:44.962Z pushedAt=2026-12-16T06:37:25.826Z nl=2 -->

**OpContextBuilderBase** is the base class of each **ContextBuilder**. It is used to construct the operator information in the subclass **context**, including the operator type, name, input/output prototype count, input/output instance count, attributes, and other information.

The inheritance relationship of **OpContextBuilderBase** is as follows:

![opcontext_builder_base](../../figures/opcontext_builder_base.png)

> [!NOTE] Note
> The **OpContextBuilderBase** base class object cannot be constructed independently. It can only be constructed through a subclass.

## Header File to Include

```cpp
#include "base/context_builder/op_context_builder_base.h"
```
