# EZ1013 Config\_Error

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:53:51.565Z pushedAt=2026-12-01T08:17:17.793Z nl=2 -->

## Error Message

The error format is as follows, where the placeholder %s indicates the parameter name:

```text
In the dynamic shape scenario, the JSON configuration file of operator %s cannot be found.
```

The following is an example of the error:

```text
In the dynamic shape scenario, the JSON configuration file of operator aclnnAdd_1_AddAiCore cannot be found.
```

## Possible Causes

1. The operator package for the corresponding soc version is not installed correctly.
2. For a custom operator, the custom operator environment variable ASCEND\_CUSTOM\_OPP\_PATH may not be configured or may be configured incorrectly.
3. For a built-in operator, the built-in operator environment variable ASCEND\_OPP\_PATH may not be configured or may be configured incorrectly.

## Solutions

1. Install the operator package for the corresponding soc version correctly.
2. Set ASCEND\_CUSTOM\_OPP\_PATH to the actual installation path of the custom operator package.
3. Set ASCEND\_OPP\_PATH to the actual installation path of the built-in operator package.
