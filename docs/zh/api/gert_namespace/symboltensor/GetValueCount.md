# GetValueCount

## 产品支持情况

全量芯片支持。

## 功能说明

获取SymbolTensor中符号值的个数；无符号值时返回0。

## 函数原型

```cpp
size_t GetValueCount() const
```

## 参数说明

无

## 返回值说明

返回符号值个数，类型为`size_t`；无符号值时返回0。

## 约束说明

返回值为0既可能表示无符号值，即`HasValue()`为`false`，也可能表示显式设置了0个元素的空值，即`HasValue()`为`true`；需要区分时请配合[HasValue](HasValue.md)使用。

## 调用示例

```cpp
if (in_tensor->HasValue()) {
    for (size_t i = 0U; i < in_tensor->GetValueCount(); ++i) {
        const ge::Expression &val = in_tensor->GetValue(i);
        // ...
    }
}
```
