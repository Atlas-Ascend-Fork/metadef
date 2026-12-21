# GetData

<!-- md-trans-meta sourceCommit=adcc463b98fd34e829460bdab3e7df93bac007e8 translatedAt=2026-12-07T07:04:55.256Z pushedAt=2026-12-16T06:37:25.891Z nl=2 -->

## Function

Obtains the pointer address to the first element. The data in **\[GetData\(\),  reinterpret\_cast\<T \*\>\(GetData\(\)\)** + **GetSize\(\)\)** is the data currently stored in the container.

## Function Prototype

```cpp
const T *GetData() const
```

## Parameters

None

## Return Value

Pointer address of the first element.

## Constraints

None

## Example

```cpp
size_t capacity = 100U;
auto cv_holder = ContinuousVector::Create<int64_t>(capacity);
auto cv = reinterpret_cast<TypedContinuousVector<int64_t> *>(cv_holder.get());
auto cap = cv->GetData();
```
