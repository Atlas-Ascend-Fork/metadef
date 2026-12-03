# SetAttachedStreamInfos

## 函数功能

为当前算子附着一组Stream信息，用于指定该算子在哪个执行流（Stream）上运行。

## 函数原型

```cpp
ge::graphStatus SetAttachedStreamInfos(std::vector<StreamInfo> &stream_info_vec) const
```

## 参数说明

|参数|输入/输出|说明|
|--|--|--|
|stream_info_vec|输入|执行流信息。`std::vector<StreamInfo>`类型。|

## 返回值说明

返回[graphStatus](../../ge_namespace/ge-graphStatus.md)状态码。

## 约束说明

`stream_info_vec`至少包含一个`StreamInfo`，且每个`StreamInfo::name`不能为空。任一条件不满足时，本函数返回`ge::GRAPH_FAILED`。

## 调用示例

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
