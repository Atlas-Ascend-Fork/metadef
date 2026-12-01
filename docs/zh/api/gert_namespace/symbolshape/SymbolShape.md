# SymbolShape

SymbolShape用于描述编译期符号化推导阶段Tensor的符号Shape，通过`ge::Expression`数组保存各个维度的常量或动态符号表达式，提供维度读写、追加、清空以及元素总个数表达式计算等接口。维数为0时表示标量。

## 需要包含的头文件

```cpp
#include <symbolic_types.h>
```
