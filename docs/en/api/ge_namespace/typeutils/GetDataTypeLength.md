# GetDataTypeLength

<!-- md-trans-meta sourceCommit=6affe18df743587d35623322a64b55c3b331fe01 translatedAt=2026-12-07T06:21:48.447Z pushedAt=2026-12-16T06:37:25.780Z nl=2 -->

## Function

Obtains the memory size occupied by a data type.

To use this API, include the **type\_utils.h** header file.

```cpp
#include "graph/utils/type_utils.h"
```

## Function Prototype

```cpp
static bool GetDataTypeLength(const ge::DataType data_type, uint32_t &length)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|data_type|Input|Data type.|
|length|Output|For common data types, returns the memory size of each element in bytes. For bit types such as DT_INT1, DT_INT4, and DT_UINT1, returns the encoded value obtained by adding 1000 to the number of bits (that is, 1000 + number of bits), rather than the number of bytes per element. To calculate the total number of bytes of an element, use the **GetSizeInBytes** API instead of directly treating this encoded value as the number of bytes.|

## Return Value

Returns **true** if the data type is obtained successfully; returns **false** if **data\_type** is not supported.

## Constraints

None

## Example

```cpp
uint32_t type_length;
ge::DataType data_type = ge::DT_INT8;
const bool ret = ge::TypeUtils::GetDataTypeLength(data_type, type_length); // type_length 1
if (!ret) {
  // ...
}
```
