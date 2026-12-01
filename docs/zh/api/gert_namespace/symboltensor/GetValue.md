# GetValue

## 产品支持情况

全量芯片支持。

## 功能说明

获取第`idx`个位置的只读符号值引用。

## 函数原型

```cpp
const ge::Expression &GetValue(size_t idx) const
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|idx|输入|符号值索引，从0开始计数。|

## 返回值说明

返回第`idx`个位置的只读`ge::Expression`引用；若当前无符号值或`idx >= GetValueCount()`，返回一个默认构造的无效`ge::Expression`，其`IsValid()`为`false`。

## 约束说明

调用方应先通过[HasValue](HasValue.md)与[GetValueCount](GetValueCount.md)判断符号值存在且`idx`合法后再读取。

## 调用示例

```cpp
if (in_tensor->HasValue() && in_tensor->GetValueCount() > 0U) {
    const ge::Expression &first_val = in_tensor->GetValue(0U);
    // ...
}
```
