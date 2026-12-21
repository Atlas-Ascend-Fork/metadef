# IONum

<!-- md-trans-meta sourceCommit=c540aab9a1707616f096246bb8590069d06c8d8d translatedAt=2026-12-07T06:39:04.037Z pushedAt=2026-12-16T06:37:25.828Z nl=2 -->

## Function

Sets the number of input/output IR prototypes of an operator, which is used to construct the **ComputeNodeInfo** information of each subclass context. By default, this API sets the number of instances of each IR prototype input/output to **1**.

## Prototype

```cpp
T &IONum(size_t input_ir_num, size_t output_ir_num)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|input_ir_num|Input|Number of input IR prototypes.|
|output_ir_num|Input|Number of output IR prototypes.|

## Return Value

Returns a reference of the subclass object type **T**, which supports chained calls on the subclass.

## Constraints

- If this API or [IOInstanceNum](IOInstanceNum.md) is called multiple times, the I/O count configuration takes effect based on the last call.
- Determine the number of inputs and outputs by calling `IONum()` or `IOInstanceNum()` before setting the tensors and their descriptions. After tensors are passed in, the I/O count configuration cannot be modified. To modify it, create a new Builder.
