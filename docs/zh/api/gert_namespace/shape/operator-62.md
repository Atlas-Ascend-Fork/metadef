# operator\[\]

## 函数功能

获取指定index轴的dim值。

## 函数原型

```cpp
const int64_t &operator[](const size_t idx) const
int64_t &operator[](const size_t idx)
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|idx|输入|dim的index，调用者需要保证index合法。|

## 返回值说明

- const int64\_t &operator\[\]\(const size\_t idx\) const：dim值。`operator[]`不检查索引，读写有效维度必须使用`idx < GetDimNum()`；`GetDimNum() <= idx < Shape::kMaxDimNum`时读到的是未保证的残留数据，`idx >= Shape::kMaxDimNum`时越出`dims_`数组，行为未定义。
- int64\_t &operator\[\]\(const size\_t idx\)：dim值。`operator[]`不检查索引，读写有效维度必须使用`idx < GetDimNum()`；`GetDimNum() <= idx < Shape::kMaxDimNum`时读到的是未保证的残留数据，`idx >= Shape::kMaxDimNum`时越出`dims_`数组，行为未定义。

## 约束说明

调用者需要保证index合法：读写已有维度时`idx < GetDimNum()`；`Shape::kMaxDimNum`是存储容量上限，越界访问行为未定义。

## 调用示例

```cpp
#include "exe_graph/runtime/shape.h"

gert::Shape shape0({3, 256, 256});
auto dim0 = shape0[0]; // 3
auto dim1 = shape0[1]; // 256
shape0[2] = 128;       // 更新第3个维度

// 错误用法：下标5不对应有效维度，不应依赖其值。
// auto dim5 = shape0[5];
// 下标达到容量上限时，访问行为未定义。
// auto invalid_dim = shape0[gert::Shape::kMaxDimNum];
```
