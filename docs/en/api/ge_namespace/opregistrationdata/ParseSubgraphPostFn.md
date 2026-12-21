# ParseSubgraphPostFn

<!-- md-trans-meta sourceCommit=939597fd64c3aa681c96aa2123c8ec484ce6a06f translatedAt=2026-12-07T06:18:08.134Z pushedAt=2026-12-16T06:37:25.773Z nl=2 -->

## Function

Registers the function implementation that maps the input/output nodes in the operator's subgraph to the operator's inputs and outputs, based on the operator type.

## Function Prototype

> [!NOTE] Note
> APIs with the string data type will be deprecated in later versions. Use APIs with a non-string data type instead.

```cpp
OpRegistrationData &ParseSubgraphPostFn(const ParseSubgraphFunc &subgraph_post_fn)
OpRegistrationData &ParseSubgraphPostFn(const ParseSubgraphFuncV2 &subgraph_post_fn)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|subgraph_post_fn|Input|Function object that maps the input/output nodes in the subgraph to the operator's inputs and outputs. For details, see **.**|

## Constraints

None

## Callback Function ParseSubgraphFuncV2

The user defines and implements the **ParseSubgraphFuncV2** function to resolve the mapping between the input/output nodes in the subgraph and the input/output of the operator. The callback function prototype is defined as follows:

```cpp
Status ParseSubgraphFuncV2(const ge::AscendString &subgraph_name, const ge::Graph &graph)
```

**Table 1** Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|subgraph_name|Input|Subgraph name.|
|graph|Input|Constructed subgraph, used to establish the correspondence between the subgraph input/output nodes and the operator inputs/outputs.|
