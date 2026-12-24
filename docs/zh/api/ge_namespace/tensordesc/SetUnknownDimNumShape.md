# SetUnknownDimNumShape

## 函数功能

设置当前tensor的shape为\{-2\}，用来表示当前shape是完全未知的。该接口仅修改当前shape，不修改origin shape（原始shape）。调用成功后仍可通过[GetOriginShape](GetOriginShape.md)接口获取之前的origin shape；如需单独设置origin shape，请调用[SetOriginShape](SetOriginShape.md)接口。

## 函数原型

```cpp
graphStatus SetUnknownDimNumShape()
```

## 参数说明

无。

## 返回值

graphStatus类型：若成功，则该值为GRAPH\_SUCCESS（即0），其他值则为执行失败。

## 异常处理

无。

## 约束说明

无。
