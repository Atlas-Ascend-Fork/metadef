# HasValue

## 产品支持情况

全量芯片支持。

## 功能说明

判断SymbolTensor是否包含符号值。未设置符号值时返回`false`；已设置符号值时返回`true`，包括个数为0的显式空值。

## 函数原型

```cpp
bool HasValue() const
```

## 参数说明

无

## 返回值说明

`true`表示已设置符号值；`false`表示无符号值。

## 约束说明

在调用`GetValueCount()`或`GetValue(idx)`读取符号值前，应先调用本接口判断是否存在符号值。

## 调用示例

```cpp
if (in_tensor != nullptr && in_tensor->HasValue()) {
    size_t count = in_tensor->GetValueCount();
    // ...
}
```
