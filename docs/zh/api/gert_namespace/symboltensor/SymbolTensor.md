# SymbolTensor

SymbolTensor用于描述编译期符号化推导阶段的符号张量，记录了张量的原始格式[SymbolShape](../symbolshape/SymbolShape.md)以及可选的张量元素符号值列表，提供符号Shape与符号值读写、符号值存在性判断等接口。其中，`HasValue()`用于区分未设置符号值与已设置符号值，包括元素个数为0的显式空值。

## 需要包含的头文件

```cpp
#include <symbolic_types.h>
```
