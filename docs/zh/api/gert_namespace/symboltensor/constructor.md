# 构造函数

## 产品支持情况

全量芯片支持。

## 功能说明

SymbolTensor构造函数与赋值运算符。

## 函数原型

- 默认构造一个无符号值的空SymbolTensor。

  ```cpp
  SymbolTensor() = default
  ```

- 仅使用原始符号Shape构造SymbolTensor，此时`HasValue()`为`false`。

  ```cpp
  SymbolTensor(const std::initializer_list<ge::Expression> &origin_symbol_shape)
  ```

- 同时使用原始符号Shape与符号值列表构造SymbolTensor，此时`HasValue()`为`true`。

  ```cpp
  SymbolTensor(const std::initializer_list<ge::Expression> &origin_symbol_shape,
               const std::initializer_list<ge::Expression> &symbolic_values)
  ```

- 拷贝构造、拷贝赋值与移动构造、移动赋值，其中拷贝操作会深拷贝符号值列表。

  ```cpp
  SymbolTensor(const SymbolTensor &other)
  SymbolTensor &operator=(const SymbolTensor &other)
  SymbolTensor(SymbolTensor &&other) noexcept = default
  SymbolTensor &operator=(SymbolTensor &&other) noexcept = default
  ```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|origin_symbol_shape|输入|原始符号Shape的维度表达式列表。|
|symbolic_values|输入|张量元素的符号值表达式列表。|
|other|输入|源SymbolTensor对象。|

## 返回值说明

构造或赋值后的SymbolTensor对象，赋值运算符返回`*this`引用。

## 约束说明

无

## 调用示例

```cpp
ge::Symbol s0("s0");
gert::SymbolTensor tensor({ge::Symbol(2)}, {s0, ge::Symbol(16)});
```
