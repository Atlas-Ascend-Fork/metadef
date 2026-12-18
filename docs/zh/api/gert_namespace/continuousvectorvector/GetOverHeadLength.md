# GetOverHeadLength

## 函数功能

获取数据描述信息的长度。

## 函数原型

```cpp
static size_t GetOverHeadLength(const size_t capacity)
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|capacity|输入|实例的最大容量。|

## 返回值说明

数据描述信息的长度（字节）。当 `capacity` 为 `0` 时，返回 `sizeof(ContinuousVectorVector)`。计算偏移表大小或总长度时发生整数溢出，则返回 `0`。

## 约束说明

无。

## 调用示例

```cpp
size_t capacity = 100U;
auto length = ContinuousVectorVector::GetOverHeadLength(capacity);
```
