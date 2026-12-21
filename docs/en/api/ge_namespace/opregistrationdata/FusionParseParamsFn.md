# FusionParseParamsFn

<!-- md-trans-meta sourceCommit=88053ee2ad310cd1c12d9c205a61162fca788ff3 translatedAt=2026-12-07T06:16:50.729Z pushedAt=2026-12-16T06:37:25.770Z nl=2 -->

## Function

Registers the function for parsing fusion operator attributes.

## Function Prototype

```cpp
OpRegistrationData &FusionParseParamsFn(const FusionParseParamFunc &fusionParseParamFn)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|**fusionParseParamFn**|Input|Function for parsing fusion operator attributes. See the callback function **FusionParseParamFunc**.|

## Constraints

For fusion operator plugins, the **FusionParseParamsFn** API will be deprecated in later versions. Use the [FusionParseParamsFn (Overload)](fusionparseparamsfn_overload.md) API to parse fusion operator attributes.

## Callback Function FusionParseParamFunc

Users customize and implement the **FusionParseParamFunc** class function to complete the mapping of attributes from the original model to the model adapted to the AI processor, and fill the results into the **Operator** class.

```cpp
Status FusionParseParamFunc(const  vector<const google::protobuf::Message *> &v_op_origin, ge::Operator  &op_dest)
```

**Table 1** Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|**v_op_origin**|Input|A protobuf-format data structure within a scope (derived from the prototxt file of the original model), containing operator attribute information.|
|**op_dest**|Output|Fusion operator data structure, which stores fusion operator information.|

For details about the **Operator** class, see [GE Graph Engine API](https://gitcode.com/cann/ge/blob/9.3.0/docs/en/api/graph_engine_api/README.md).
