# MallocAdvise

<!-- md-trans-meta sourceCommit=9a563be1f4f90ee2d9841d78ad00053a01ec46a9 translatedAt=2026-12-07T06:13:52.091Z pushedAt=2026-12-16T06:37:25.763Z nl=2 -->

## Function

Allocates device memory of the specified **size** in the user memory pool, with the suggested memory address being **addr**.

## Function Prototype

```cpp
virtual MemBlock *MallocAdvise(size_t size, void *addr)
```

## Parameters

|Parameter|Input/Output|Description|
|--|--|--|
|size|Input|Specifies the memory size to be allocated.|
|addr|Input|Suggested memory address to be allocated.|

## Return Value

Returns a [MemBlock](../memblock/MemBlock.md) pointer.

## Exception Handling

None

## Constraints

The default implementation ignores `addr` and passes `size` to [Malloc](Malloc.md). To customize how the recommended address is handled, override this API in a derived class.
