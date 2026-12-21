# SetSize

<!-- md-trans-meta sourceCommit=103e11051099e4a821a1209f1a91a4bb83fff087 translatedAt=2026-12-07T06:26:38.091Z pushedAt=2026-12-16T06:37:25.797Z nl=2 -->

## Function

Sets the number of currently stored elements.

## Function Prototype

```cpp
ge::graphStatus SetSize(const size_t size)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|**size**|Input|Number of currently stored elements.|

## Return Value

Returns **ge::GRAPH\_SUCCESS** on success.

Returns **ge::GRAPH\_PARAM\_OUT\_OF\_RANGE** when the set **size** is greater than **capacity**.

## Constraints

None

## Example

```cpp
size_t capacity = 100U;
auto cv_holder = ContinuousVector::Create<int64_t>(capacity);
auto cv = reinterpret_cast<ContinuousVector *>(cv_holder.get());
auto ret = cv->SetSize(10U); // ge::GRAPH_SUCCESS
ret = cv->SetSize(101U); // ge::GRAPH_PARAM_OUT_OF_RANGE
```
