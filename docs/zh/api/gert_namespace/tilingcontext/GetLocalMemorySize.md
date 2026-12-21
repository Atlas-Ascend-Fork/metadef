# GetLocalMemorySize

## 函数功能

SIMT算子获取所需的Dynamic Unified Buffer大小。

**该接口废弃，并将在后续版本移除，请使用[GetDynUBufSize](GetDynUBufSize.md)获取所需Dynamic Unified Buffer大小。**

## 函数原型

```cpp
uint32_t GetLocalMemorySize() const
```

## 参数说明

无。

## 返回值说明

返回Dynamic Unified Buffer大小。输出槽存在且之前没有调用SetDynUBufSize或SetLocalMemorySize成功设置时，返回初始值`0`；当TilingContext未提供对应输出槽位时，返回`std::numeric_limits<uint32_t>::max()`。

## 约束说明

无。

## 调用示例

```cpp
ge::graphStatus Tiling4XXX(TilingContext* context) {
  const uint32_t local_memory_size = context->GetLocalMemorySize();
  if (local_memory_size == std::numeric_limits<uint32_t>::max()) {
    return ge::GRAPH_FAILED;
  }
  // ...
  return ge::GRAPH_SUCCESS;
}
```
