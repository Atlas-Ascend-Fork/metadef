# InferSymbol

<!-- md-trans-meta sourceCommit=a66829cd3e50ec286bf3be7e01b95f0c20ce9ca4 translatedAt=2026-12-07T06:39:24.026Z pushedAt=2026-12-16T06:37:25.829Z nl=2 -->

## Supported Products

Supported on all chips.

## Function Description

Registers the InferSymbol function of an operator, which is used to derive the symbol shape of the operator output during the dynamic symbol derivation phase, or to represent tensor element contents with symbol expressions in shape computation and value-dependent scenarios.

You need to write a function of the **InferSymbolKernelFunc** type for the operator and register it using this API.

The **InferSymbolKernelFunc** type is defined as follows:

```cpp
using InferSymbolKernelFunc = UINT32 (*)(InferSymbolContext *);
```

The prototype of the InferSymbol function is fixed. It accepts an [InferSymbolContext](../infersymbolcontext/InferSymbolContext.md) pointer as input, on which you can obtain the symbol shapes and symbol tensor pointers of the inputs and outputs, as well as operator attributes, names, and other information through the base class `ExtendedKernelContext`. The callback return value semantics are as follows:

- `ge::GRAPH_SUCCESS`: Symbol derivation succeeds. The framework writes the output symbol shape or symbol tensor back to the operator output and propagates it to the successor nodes.
- `ge::GRAPH_NOT_CHANGED`: The input provides no symbol information, or symbol derivation cannot be completed in the current scenario. The framework skips the custom symbol derivation of this node and continues the regular compilation process without interrupting compilation.
- Other return values, such as `ge::GRAPH_FAILED` and `ge::GRAPH_PARAM_INVALID`: Derivation fails, and compilation reports an error and exits.

## Prototype

```cpp
OpImplRegisterV2 &InferSymbol(InferSymbolKernelFunc infer_symbol_func)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|infer_symbol_func|Input|Custom InferSymbol function to register, of the **InferSymbolKernelFunc** type.|

## Return Value

Returns a reference to the **OpImplRegisterV2** object, which now additionally registers the InferSymbol function `infer_symbol_func`.

## Constraints

It can be registered together with [InferShape](InferShape.md), and they do not affect each other.
