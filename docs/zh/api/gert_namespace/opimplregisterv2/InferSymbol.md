# InferSymbol

## 产品支持情况

全量芯片支持。

## 功能说明

注册算子的InferSymbol函数，用于在动态符号化推导阶段推导算子输出的符号Shape，或在Shape计算、值依赖场景下用符号表达式表示张量元素内容。

用户需要为算子编写一个InferSymbolKernelFunc类型的函数，并使用该接口进行注册。

InferSymbolKernelFunc类型定义如下：

```cpp
using InferSymbolKernelFunc = UINT32 (*)(InferSymbolContext *);
```

InferSymbol函数的原型是确定的，其接受一个[InferSymbolContext](../infersymbolcontext/InferSymbolContext.md)指针作为输入，在此context上可以获取输入、输出的符号Shape与符号Tensor指针，以及通过基类`ExtendedKernelContext`获取算子属性、名称等信息。回调函数返回值语义如下：

- `ge::GRAPH_SUCCESS`：符号推导成功，框架将输出符号Shape或符号Tensor写回算子输出并向后继节点传播。
- `ge::GRAPH_NOT_CHANGED`：输入未提供符号信息或当前场景无法完成符号推导，框架将跳过该节点的自定义符号推导并继续常规编译流程，不会中断编译。
- 其他返回值，例如`ge::GRAPH_FAILED`、`ge::GRAPH_PARAM_INVALID`：推导失败，编译报错退出。

## 函数原型

```cpp
OpImplRegisterV2 &InferSymbol(InferSymbolKernelFunc infer_symbol_func)
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|infer_symbol_func|输入|要注册的自定义InferSymbol函数，类型为InferSymbolKernelFunc。|

## 返回值说明

返回算子的OpImplRegisterV2对象引用，该对象新增注册了InferSymbol函数`infer_symbol_func`。

## 约束说明

可与[InferShape](InferShape.md)同时注册，互不影响。
