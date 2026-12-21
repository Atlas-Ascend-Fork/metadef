# AutoMappingFn

<!-- md-trans-meta sourceCommit=88053ee2ad310cd1c12d9c205a61162fca788ff3 translatedAt=2026-12-07T06:16:12.230Z pushedAt=2026-12-16T06:37:25.769Z nl=2 -->

## Function

Automatic mapping callback function.

## Function Prototype

```cpp
Status AutoMappingFn(const google::protobuf::Message *op_src, ge::Operator &op)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|op_src|Input|Operator in the original model before conversion, containing the attributes of the operator in the original model.|
|op|Input|Operator adapted to the AI processor.|

For details about the Operator class, see [GE Graph Engine API](https://gitcode.com/cann/ge/blob/9.3.0/docs/en/api/graph_engine_api/README.md).

## Constraints

If the attributes of the original TensorFlow operator and the operator adapted to the AI processor cannot be mapped one-to-one, the **AutoMappingFn** function cannot be applied to the callback function [ParseParamsByOperatorFn](ParseParamsByOperatorFn.md). In this scenario, use the [AutoMappingByOpFn](AutoMappingByOpFn.md) API in the callback function [ParseParamsByOperatorFn](ParseParamsByOperatorFn.md) to automatically parse the attributes that can be mapped successfully. For a usage example, see [Example](AutoMappingByOpFn.md#example).
