# Introduction

<!-- md-trans-meta sourceCommit=4f14603c7b378b269cb37ab391a7ec158d4231f5 translatedAt=2026-12-07T06:25:28.548Z pushedAt=2026-12-16T06:37:25.794Z nl=2 -->

ComputeNodeInfo is used to serialize and store the compilation information of an operator, including the operator type, operator name, number of inputs and outputs, basic compile-time tensor information (**CompileTimeTensorDesc**), and input/output instantiation information (**AnchorInstanceInfo**). In addition, this class supports getting and setting the values of attributes defined in the operator prototype (**RuntimeAttrs**). The serialized memory space of **ComputeNodeInfo** is laid out in a flat manner, with the memory arranged in the following order: **ComputeNodeInfo** data members, input **AnchorInstanceInfo**, input/output **CompileTimeTensorDesc**, **RuntimeAttrs**, and output **AnchorInstanceInfo**.

## Header Files to Include

```cpp
#include <compute_node_info.h>
```
