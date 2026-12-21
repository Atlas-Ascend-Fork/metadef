# GetExecuteMode

<!-- md-trans-meta sourceCommit=5dea46e9bc41c05e7692f2ec8ab097188c5c1b67 translatedAt=2026-12-07T06:27:33.014Z pushedAt=2026-12-16T06:37:25.799Z nl=2 -->

## Function

Returns the execution mode in which the current operator runs.

## Function Prototype

```cpp
ExecuteMode GetExecuteMode() const
```

## Parameters

None

## Return Value

Returns the **ExecuteMode** enumeration value, indicating the execution mode of the current operator.

```cpp
enum class ExecuteMode {
  kStaticOffloadExecute, // Executes in static graph mode.
  kDynamicExecute, // Executes in dynamic graph mode.
  kEnd  //end
};
```

## Constraints

None

## Example

```cpp
ExecuteMode  GetExecuteMode(ExeResGenerationContext *context) {
  ExecuteMode mode = context->GetExecuteMode();
  ...
}
```
