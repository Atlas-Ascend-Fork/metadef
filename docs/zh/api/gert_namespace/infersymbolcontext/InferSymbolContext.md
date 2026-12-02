# InferSymbolContext

InferSymbolContext继承自ExtendedKernelContext，是一个用于符号化推导的上下文类。该类的主要作用是在推导算子输出符号Shape和符号Tensor的过程中，提供输入输出符号Shape与符号Tensor访问接口。对于推导过程依赖输入张量值或需要输出符号值的算子，该类提供了GetInputSymbolTensor、GetOutputSymbolTensor等接口。

InferSymbolContext继承关系图如下：

![infersymbol_context](../../figures/infersymbol_context.png)

## 需要包含的头文件

```cpp
#include <infer_symbol_context.h>
```
