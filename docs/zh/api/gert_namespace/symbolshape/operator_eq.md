# operator==

## 产品支持情况

全量芯片支持。

## 功能说明

判断当前SymbolShape与另一个SymbolShape是否相等。当两者维数相等，且逐维比较时两侧`IsValid()`均为true的位置表达式相等，则认为相等；任一侧维度为无效表达式时，该维视为相等。

## 函数原型

```cpp
bool operator==(const SymbolShape &rht) const
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|rht|输入|待比较的另一个SymbolShape对象。|

## 返回值说明

`true`表示相等，`false`表示不相等。

## 约束说明

无

## 调用示例

```cpp
ge::Symbol s0("s0");
gert::SymbolShape shape0({s0, ge::Symbol(16)});
gert::SymbolShape shape1({s0, ge::Symbol(16)});
bool is_same = (shape0 == shape1); // true
```
