# SetAttachedStreamInfos

<!-- md-trans-meta sourceCommit=ea046bd50b7a6b8b6ef9ddbedb3c55664c72b8ae translatedAt=2026-10-09T02:49:47.265Z pushedAt=2026-10-15T03:48:04.871Z -->

## Function

Attaches a set of stream information to the current operator to specify the execution stream on which the operator runs.

## Function Prototype

```cpp
ge::graphStatus SetAttachedStreamInfos(std::vector<StreamInfo> &stream_info_vec) const
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|stream_info_vec|Input|Execution stream information, which is of the `std::vector<StreamInfo>` type.|

## Return Value

Returns the [graphStatus](../../ge_namespace/ge-graphStatus.md) status code.

## Constraints

`stream_info_vec` must contain at least one `StreamInfo`, and every `StreamInfo::name` must be non-empty. If either condition is violated, the function returns `ge::GRAPH_FAILED`.

## Example

```cpp
ge::graphStatus SetAttachedStreamInfos(ExeResGenerationContext* context) {
  std::vector<StreamInfo> stream_info_vec;
  StreamInfo stream_info;
  stream_info.name = "tiling";
  stream_info_vec.emplace_back(stream_info);
  auto status = context->SetAttachedStreamInfos(stream_info_vec);
  ...
}
```
