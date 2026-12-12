# Precision Evaluation Standard for Open-Source Operators

<!-- md-trans-meta sourceCommit=unknown translatedAt=2026-11-24T07:59:10.326Z pushedAt=2026-12-01T08:17:17.912Z nl=2 -->

## 0. Applicable Scope

This standard applies to **floating-point computation operators**. For integer computation operators and data movement operators, standards must be defined separately according to the actual needs.

---

## 1. Test Case Generation Rules

The input of an open-source operator consists of two parts: tensors and attributes. Test cases must cover the typical and edge cases of the operator across all scenarios to ensure the comprehensiveness of precision evaluation.

### 1.1 Test Case Scale Requirements

| Item | Description |
| -------- | ------ |
| **Combination** | Cover **all valid combinations** of the **data types**, **data formats**, **data dimensions**, and **attribute value ranges** supported by the operator. |
| **Data type** | Cover all data types supported by the operator. |

> Note: No fixed lower limit is set for the number of test cases (such as ≥ 1,000). The emphasis is on **full coverage of input combinations** rather than mechanically requiring a specific number of test cases.

### 1.2 Tensor Generation Rules

| Dimension | Rule |
| ------ | ---------- |
| **Data** | Cover the dimension range supported by the operator (1-8 dimensions). Dimension values are taken from $[1, 2^{20}]$, using two values: a power of 2 and a power of 2 minus 1. The total element count must not exceed 2^34. |
| **Data format** | Cover all data formats supported by the operator (ND, NCHW, etc.). |

**Stride and Combination Generation**: Orthogonal combination traversal must be performed among parameter types. The value range coverage strategy is as follows:

| Distribution Type | Ratio | Value Range | Generation Logic |
| --------- | ------ | ---------- | ---------- |
| Uniform distribution | 50% | [-5, 5] | Random uniform sampling |
| Normal distribution | 50% | μ ∈ [-5, 5], σ ∈ [0.1, 2] | Random sampling of μ and σ, then generation |

### 1.3 Attr Generation Rules

| Parameter Type | Rule |
| ---------- | ---------- |
| Scalar | Cover all equivalence classes. |
| Boolean | Cover True and False. |
| Enumeration | Cover all supported values. |

Combination traversal must be performed among all parameter types.

### 1.4 Tests for Special Cases

| Case | Description | Requirement |
| ------ | ------ | ---------- |
| Empty tensor | A tensor with a dimension of 0 | Cover at least once for each data type and each tensor. |
| Scalar tensor | A tensor with shape [1] | Cover each data type. |
| Edge case test | Lower edge: All dimensions of shape are 1. Upper edge: A dimension of `shape` takes the maximum value. | Cover all. |
| INF/-INF/NAN | Input element values traverse nan, inf, -inf, [-inf, inf] | Generate test cases with different shapes for each data type and each value. |

> Note: Test cases for special scenarios are not orthogonally combined with regular test cases.

---

## 2. Error Metrics and Pass Criteria

### 2.1 Error Metrics

This standard uses the **mixed tolerance** metric for determination, which is an element-wise comparison method combining absolute tolerance (atol) and relative tolerance (rtol).

#### 2.1.1 Element-wise Pass Condition

For each element in the output tensor, the element is determined passed when the following condition is satisfied:

$$
|actual - golden| \leq atol + rtol \times |golden|
$$

Where:

- **atol**: Ensures a reasonable error range in scenarios with small values (the golden close to 0), naturally avoiding the division-by-zero issue.
- **rtol**: Ensures relative precision in scenarios with large values.

#### 2.1.2 Overall Pass Conditions

Define the **matched ratio** as the ratio of the number of passing elements to the total element count:

$$
\text{matched\_ratio} = \frac{\text{ number of passing elements }}{\text{ total element count}}
$$

A test case is determined passed when both of the following conditions are satisfied simultaneously:

(1) `matched_ratio ≥ required_matched_ratio`
(2) `max_abs_error ≤ max_abs_error_limit`

Where:

- `max_abs_error` is the maximum absolute error among all **finite-value comparison points** (where both actual and golden values are finite) in the test case; ±inf/NaN elements do not participate in the selection of this value and are compared according to the narrowing rules in Section 2.3.
- `max_abs_error_limit` is the hard upper limit of the absolute error, dynamically calculated based on the value range where the maximum absolute error point resides: `max_abs_error_limit = max(fallback value, 32 * ULP(g_low))`, where `g_low` is the golden value at the maximum absolute error point after narrowing to the actual operator output data type (see the threshold table in Section 2.2 for the fallback value).

### 2.2 Mixed Tolerance Threshold Table

<table style="width: 100%; border-collapse: collapse;">
    <thead>
      <tr>
        <th style="text-align: center; border: 1px solid #ddd; padding: 8px;">Data Type</th>
        <th style="text-align: center; border: 1px solid #ddd; padding: 8px;"><strong>FLOAT16</strong></th>
        <th style="text-align: center; border: 1px solid #ddd; padding: 8px;"><strong>BFLOAT16</strong></th>
        <th style="text-align: center; border: 1px solid #ddd; padding: 8px;"><strong>FLOAT32</strong></th>
        <th style="text-align: center; border: 1px solid #ddd; padding: 8px;"><strong>HiFLOAT32</strong></th>
        <th style="text-align: center; border: 1px solid #ddd; padding: 8px;"><strong>FLOAT8 E4M3</strong></th>
        <th style="text-align: center; border: 1px solid #ddd; padding: 8px;"><strong>FLOAT8 E5M2</strong></th>
      </tr>
    </thead>
    <tbody>
      <tr>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;"><strong>rtol</strong></td>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;">2<sup>-10</sup> (1e-3)</td>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;">2<sup>-7</sup> (7.8e-3)</td>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;">2<sup>-13</sup> (1.2e-4)</td>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;">2<sup>-10</sup> (1e-3)</td>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;">2<sup>-3</sup> (0.125)</td>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;">2<sup>-2</sup> (0.25)</td>
      </tr>
      <tr>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;"><strong>atol</strong></td>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;">2<sup>-10</sup> (1e-3)</td>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;">2<sup>-7</sup> (7.8e-3)</td>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;">2<sup>-13</sup> (1.2e-4)</td>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;">2<sup>-10</sup> (1e-3)</td>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;">2<sup>-3</sup> (0.125)</td>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;">2<sup>-2</sup> (0.25)</td>
      </tr>
      <tr>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;"><strong>required_matched_ratio</strong></td>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;" colspan="6">0.99</td>
      </tr>
      <tr>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;"><strong>max_abs_error_limit</strong></td>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;">1e-1 or 32 * ULP</td>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;">1e-1 or 32 * ULP</td>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;">1e-2 or 32 * ULP</td>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;">1e-1 or 32 * ULP</td>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;">1e-0 or 32 * ULP</td>
        <td style="text-align: center; border: 1px solid #ddd; padding: 8px;">1e-0 or 32 * ULP</td>
      </tr>
    </tbody>
</table>

**Note**:

- The current threshold for interception is around 1 ULP at each numerical precision. Large-number reduction may introduce larger precision errors and cause false positives, so it can be relaxed to 2 ULP as appropriate.
- In the `max_abs_error_limit` row of the table, `or` means taking the larger of the two items; for the anchor and calculation basis of `ULP` (adaptively scaled with the tested data type and the value range of the maximum error point), see the definition in Section 2.1.2

### 2.3 Pass Determination

**Single-golden comparison**: Directly compare against a single precision golden value of a higher-precision implementation (CPU or a combination of Ascend small operators).

A test case is determined to pass the precision check when it simultaneously satisfies `matched_ratio ≥ required_matched_ratio` and `max_abs_error ≤ max_abs_error_limit`.

During comparison, if the actual operator output is `±inf` while the golden is a finite value, the golden must first be reduced in precision (narrowed) to the actual operator output data type before comparison: narrowing uses round-to-nearest-even rounding, and values exceeding the representable range of that data type are converted to `±inf` (IEEE 754 semantics). After narrowing, if both sides are `±inf` with the same sign, the point is considered to pass.
