# IOInstanceNum

<!-- md-trans-meta sourceCommit=c540aab9a1707616f096246bb8590069d06c8d8d translatedAt=2026-12-07T06:39:10.768Z pushedAt=2026-12-16T06:37:25.828Z nl=2 -->

## Function

When the number of instances of an input IR prototype is not 1 (typically in optional input or dynamic input scenarios), set the number of instances of each input IR prototype of the operator to construct the **ComputeNodeInfo** information of each subclass context.

## Prototype

```cpp
T &IOInstanceNum(const std::vector<uint32_t> &input_instance_num, const std::vector<uint32_t> &output_instance_num)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|input_instance_num|Input|A vector array input. The size of the vector represents the number of inputs of the operator prototype, and the number at each position in the vector array represents the number of instances of each IR prototype input.|
|output_instance_num|Input|A vector array input. The size of the vector represents the number of outputs of the operator prototype, and the number at each position in the vector array represents the number of instances of each IR prototype output.|

## Return Value

Returns a reference of the subclass object type **T**, which supports chained calls on the subclass.

## Constraints

- If this API or [IONum](IONum.md) is called multiple times, the input/output quantity configuration is determined by the last call.
- Determine the number of inputs and outputs through `IONum()` or `IOInstanceNum()` before setting the tensor and its description. After a tensor is passed in, the input/output quantity configuration must not be modified. To modify it, create a new Builder.
