# AutoMappingByOpFn

<!-- md-trans-meta sourceCommit=88053ee2ad310cd1c12d9c205a61162fca788ff3 translatedAt=2026-12-07T06:15:47.443Z pushedAt=2026-12-16T06:37:25.767Z nl=2 -->

## Function

Automatic mapping callback function.

## Function Prototype

```cpp
Status AutoMappingByOpFn(const ge::Operator &op_src, ge::Operator &op);
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|**op_src**|Input|Operator in the original model before conversion, containing the attributes of the operator in the original model.|
|**op**|Input|Operator adapted to the AI processor.|

For details about the **Operator** class, see [GE Graph Engine API](https://gitcode.com/cann/ge/blob/9.3.0/docs/en/api/graph_engine_api/README.md).

## Example

Scenario where the attributes of the original TensorFlow operator and the operator adapted to the AI processor are mapped one-to-one:

```cpp
REGISTER_CUSTOM_OP("SoftplusGrad")
.FrameworkType(TENSORFLOW)
.OriginOpType("SoftplusGrad")
.ParseParamsByOperatorFn(AutoMappingByOpFn)
.ImplyType(ImplyType::TVM);
```

Scenario where the attributes of the original TensorFlow operator and the operator adapted to the AI processor cannot be mapped one-to-one:

```cpp
domi::Status ParseResizeArea(const ge::Operator &op_src, ge::Operator& op)
  {
    AutoMappingByOpFn(op_src, op);

    ge::TensorDesc input_tensor = op.GetInputDesc("images");
    input_tensor.SetOriginFormat(ge::FORMAT_NHWC);
    input_tensor.SetFormat(ge::FORMAT_NHWC);
    auto ret = op.UpdateInputDesc("images", input_tensor);
    if(ret != ge::GRAPH_SUCCESS){
        return domi::FAILED;
    }
    ge::TensorDesc output_tensor = op.GetOutputDesc("y");
    output_tensor.SetOriginFormat(ge::FORMAT_NHWC);
    output_tensor.SetFormat(ge::FORMAT_NHWC);
    auto ret_output = op.UpdateOutputDesc("y", output_tensor);
    if(ret_output != ge::GRAPH_SUCCESS){
        return domi::FAILED;
    }
    return domi::SUCCESS;
  }
// register ResizeArea op to GE
REGISTER_CUSTOM_OP("ResizeArea")
  .FrameworkType(TENSORFLOW)
  .OriginOpType("ResizeArea")
  .ParseParamsByOperatorFn(ParseResizeArea)
  .ImplyType(ImplyType::AI_CPU);
```
