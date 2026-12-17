# GetCompileInfo

## 函数功能

获取编译信息CompileInfo。

本方法用以获取算子TilingParse解析出来的编译信息，具体信息看具体算子对应的CompileInfo结构体。例如，对于Add算子来说，其编译信息如下：

```cpp
struct AddCompileInfo {
  int64_t a;  // 输入a
  int64_t b;  // 输入b
};
```

## 函数原型

```cpp
template<typename T> const T *GetCompileInfo() const

const void *GetCompileInfo() const
```

## 参数说明

|参数|说明|
|--|--|
|T|模板参数，必须与实际的 CompileInfo 类型一致。|

## 返回值说明

- 模板重载返回 `const T *`，根据调用方指定的类型转换指针。

- 无模板参数的重载返回 `const void *`。

两个重载在计算节点信息缺失、CompileInfo 输入槽缺失或槽内指针为空时均返回 `nullptr`。

## 约束说明

无。

## 调用示例

```cpp
ge::graphStatus TilingForAdd(TilingContext *context) {
  auto ci = context->GetCompileInfo<AddCompileInfo>();
  GE_ASSERT_NOTNULL(ci);
  ...
}
```
