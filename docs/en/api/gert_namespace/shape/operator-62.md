# operator\[\]

<!-- md-trans-meta sourceCommit=ea046bd50b7a6b8b6ef9ddbedb3c55664c72b8ae translatedAt=2026-10-09T03:59:29.493Z pushedAt=2026-10-15T03:48:04.996Z -->

## Function

Obtains the **dim** value of the specified **index** axis.

## Function Prototype

```cpp
const int64_t &operator[](const size_t idx) const
int64_t &operator[](const size_t idx)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|idx|Input|Index of **dim**. The caller must ensure that the index is valid.|

## Return Value

- **const int64\_t &operator\[\]\(const size\_t idx\) const**: **dim** value. `operator[]` performs no index check; use `idx < GetDimNum()` to access an existing axis. When `GetDimNum() <= idx < Shape::kMaxDimNum`, the value read is not guaranteed; when `idx >= Shape::kMaxDimNum`, the access is outside `dims_` and the behavior is undefined.
- **int64\_t &operator\[\]\(const size\_t idx\)**: **dim** value. `operator[]` performs no index check; use `idx < GetDimNum()` to access an existing axis. When `GetDimNum() <= idx < Shape::kMaxDimNum`, the value read is not guaranteed; when `idx >= Shape::kMaxDimNum`, the access is outside `dims_` and the behavior is undefined.

## Constraints

The caller must ensure that the index is valid: use `idx < GetDimNum()` to access an existing axis. **Shape::kMaxDimNum** is the storage capacity; out-of-bounds access has undefined behavior.

## Example

```cpp
#include "exe_graph/runtime/shape.h"

gert::Shape shape0({3, 256, 256});
auto dim0 = shape0[0]; // 3
auto dim1 = shape0[1]; // 256
shape0[2] = 128;       // Update the third dimension.

// Incorrect usage: index 5 is not a valid dimension. Do not rely on its value.
// auto dim5 = shape0[5];
// Access at the capacity limit is undefined.
// auto invalid_dim = shape0[gert::Shape::kMaxDimNum];
```
