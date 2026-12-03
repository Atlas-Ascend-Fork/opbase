# CREATE\_EXECUTOR

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:24:59.367Z pushedAt=2026-12-01T08:17:17.143Z nl=2 -->

## Function

Creates a `UniqueExecutor` object, which is the factory class of `aclOpExecutor`.

## Prototype

```cpp
CREATE_EXECUTOR()
```

## Parameters

None

## Constraints

- This macro must be called before `aclOpExecutor` is used.
- Before the L2 first-phase API returns, call ReleaseTo to transfer the `UniqueExecutor` created by the macro to the `aclOpExecutor` passed as an input parameter of the L2 first-phase API.

## Examples

```cpp
// Create the executor.
auto uniqueExecutor = CREATE_EXECUTOR();
```
