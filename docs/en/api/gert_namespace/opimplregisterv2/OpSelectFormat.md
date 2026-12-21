# OpSelectFormat

<!-- md-trans-meta sourceCommit=c121bf3054f1c7736b427cf826da4face4309bbf translatedAt=2026-12-07T06:40:41.162Z pushedAt=2026-12-16T06:37:25.832Z nl=2 -->

## Function

Registers a format selection function to obtain the data type and data format, allowing the operator to check the support information on its own.

## Function Prototype

```cpp
OpImplRegisterV2 &OpSelectFormat(OP_CHECK_FUNC_V2 op_select_format_func)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|op_select_format_func|Input|**OP_CHECK_FUNC_V2** function to be registered. The **OP_CHECK_FUNC_V2** type is defined as follows:<br>`using OP_CHECK_FUNC_V2 = ge::graphStatus (*)(const OpCheckContext *context, ge::AscendString &result);`|

## Return Value

Returns the **OpImplRegisterV2** object of the operator, which newly registers the **OP\_CHECK\_FUNC\_V2** function.

## Constraints

None
