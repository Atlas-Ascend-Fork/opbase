# EZ1005 File\_Operation\_Error\_Parse

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:52:58.831Z pushedAt=2026-12-01T08:17:17.773Z nl=2 -->

## Error Message

Below is the error message format. The placeholder %s represents the file name and the error cause in order:

```text
Failed to parse file %s. Reason: %s.
```

The following is an error example:

```text
Failed to parse file /home/developer/Ascend/cann-9.0.0/opp/built-in/op_impl/ai_core/tbe/config/ascendxxx/aic-ascendxxxx-ops-info-oam.json. Reason: The operator JSON file is not in the standard key-value structure.
```

## Possible Causes

1. The built-in operator JSON file is corrupted.
2. The custom operator JSON file is corrupted.

## Solutions

1. Reinstall the built-in operator package.
2. Reinstall the custom operator package.
