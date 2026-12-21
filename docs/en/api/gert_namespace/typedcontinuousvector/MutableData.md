# MutableData

<!-- md-trans-meta sourceCommit=adcc463b98fd34e829460bdab3e7df93bac007e8 translatedAt=2026-12-07T07:05:00.602Z pushedAt=2026-12-16T06:37:25.891Z nl=2 -->

## Function

Obtains the pointer address of the first element. **\[MutableData\(\),  reinterpret\_cast\<T \*\>\(MutableData\(\)\)** + **GetSize\(\)\)**  contains the data currently stored in the container.

Compared with the [GetData](GetData.md) API, the content pointed to by the pointer address is mutable.

## Function Prototype

```cpp
T *MutableData()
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
auto cap = cv->MutableData();
```
