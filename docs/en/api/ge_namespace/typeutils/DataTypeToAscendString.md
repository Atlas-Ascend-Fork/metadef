# DataTypeToAscendString

<!-- md-trans-meta sourceCommit=cbb7e306e2228e7698300e5dd6c0d77120ef38fb translatedAt=2026-12-07T06:21:24.595Z pushedAt=2026-12-16T06:37:25.777Z nl=2 -->

## Function

Converts a **DataType** value into its string representation.

To use this API, include the **type\_utils.h** header file.

```cpp
#include "graph/utils/type_utils.h"
```

## Function Prototype

```cpp
static AscendString DataTypeToAscendString(const DataType &data_type)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|data_type|Input|**DataType** to be converted. For supported **DataType** values, see [DataType](../DataType.md).|

## Return Value

Returns the converted DataType string of the [AscendString](../ascendstring/AscendString.md) type. If an unmapped DataType value (for example, `DT_MAX`) is passed, `UNDEFINED` is returned.

## Constraints

None

## Example

```cpp
DataType data_type = ge::DT_UINT32;
auto type_str = ge::TypeUtils::DataTypeToAscendString(data_type); // "DT_UINT32"
const char *ptr = type_str.GetString();  // Obtain the char* pointer.
```
