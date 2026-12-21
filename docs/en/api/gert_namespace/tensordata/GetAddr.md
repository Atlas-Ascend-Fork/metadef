# GetAddr

<!-- md-trans-meta sourceCommit=d45e3f8dd7684077fd47c6fd39703cb7f9c8dedd translatedAt=2026-12-07T06:54:49.878Z pushedAt=2026-12-16T06:37:25.865Z nl=2 -->

## Function

Obtains the address of the tensor data. If the **manager** function exists, the address is provided by the **manager** function.

## Function Prototype

```cpp
TensorAddress GetAddr() const
```

## Parameters

None

## Return Value

Tensor address. Returns `nullptr` when the internal address is empty or the manager returns a value other than `ge::GRAPH_SUCCESS` for the `kGetTensorAddress` operation; returns the address set by the callback when the callback succeeds.

## Constraints

None

## Example

```cpp
auto addr = reinterpret_cast<void *>(0x10);
TensorData td(addr, nullptr);
auto tensor_addr = td.GetAddr(); // 0x10
```
