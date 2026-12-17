# GetDim

## 函数功能

获取对应idx轴的dim值。

## 函数原型

```cpp
int64_t GetDim(const size_t idx) const
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|idx|输入|dim的index，调用者需要保证index合法。|

## 返回值说明

dim值。当`idx >= Shape::kMaxDimNum`时，返回`kInvalidDimValue`，表示无效维度值。

```cpp
int64_t kInvalidDimValue = -9223372036854775808;
```

## 约束说明

调用者需要保证index合法：读取已有维度时`idx < GetDimNum()`；`Shape::kMaxDimNum`是存储容量上限，仅在`GetDim()`中作为返回`kInvalidDimValue`的阈值。

## 调用示例

```cpp
#include "exe_graph/runtime/shape.h"

gert::Shape shape0({3, 256, 256});
auto dim0 = shape0.GetDim(0); // 3
auto invalid_dim = shape0.GetDim(gert::Shape::kMaxDimNum); // kInvalidDimValue
```
