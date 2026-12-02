# SymbolShape构造函数

## 产品支持情况

全量芯片支持。

## 功能说明

SymbolShape构造函数与赋值运算符。

## 函数原型

- 默认构造一个符号Shape，维度列表为空，维数为0。

  ```cpp
  SymbolShape() = default
  ```

- 通过维度表达式列表构造符号Shape。

  ```cpp
  SymbolShape(const std::initializer_list<ge::Expression> &args)
  ```

- 默认实现的拷贝构造、拷贝赋值、移动构造与移动赋值。

  ```cpp
  SymbolShape(const SymbolShape &other) = default
  SymbolShape &operator=(const SymbolShape &other) = default
  SymbolShape(SymbolShape &&other) = default
  SymbolShape &operator=(SymbolShape &&other) = default
  ```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|args|输入|各维度的符号表达式列表，元素类型为`ge::Expression`。|
|other|输入|源SymbolShape对象。|

## 返回值说明

构造或赋值后的SymbolShape对象，赋值运算符返回`*this`引用。

## 约束说明

无

## 调用示例

```cpp
ge::Symbol s0("s0");
gert::SymbolShape shape({s0, ge::Symbol(16)});
```
