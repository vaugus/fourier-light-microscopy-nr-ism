# Application Output Format

## 1. Overview

The application produces two types of output during image processing:

1. **CSV output:** A tabular representation of the information extracted from each processed image.
2. **Numerical output:** An array of double-precision floating-point values generated during processing.

## 2. CSV Output

### 2.1 Structure

The CSV file contains a dynamically determined number of columns. The header consists of sequential integer identifiers, starting at `0` and ending at `N`.

Each subsequent row represents one processed image.

| Property | Description |
|---|---|
| Format | CSV (Comma-Separated Values) |
| Header | Sequential integer identifiers (`0` to `N`) |
| Rows | One row per processed image |
| Columns | Dynamically determined during processing |
| Data type | To be investigated |
| Delimiter | To be confirmed |

### 2.2 Column Description

The following table documents the meaning of each column.

| Column ID | Description | Data Type | Unit / Range |
|---:|---|---|---|
| `0` | TBD | TBD | TBD |
| `1` | TBD | TBD | TBD |
| `2` | TBD | TBD | TBD |
| `...` | ... | ... | ... |
| `N` | TBD | TBD | TBD |

*Note: The number of columns depends on the processing configuration or parameters.*

## 3. Numerical Output

### 3.1 Structure

The application also produces an array of double-precision floating-point values (`double`).

| Property | Description |
|---|---|
| Format | Array of `double` |
| Storage | Currently printed to the terminal |
| Array size | To be investigated |
| Generation | During image processing |

### 3.2 Value Description

| Index | Description | Unit / Range |
|---:|---|---|
| `0` | TBD | TBD |
| `1` | TBD | TBD |
| `2` | TBD | TBD |
| `...` | ... | ... |

## 4. Additional Notes

- The CSV output and numerical array are generated as part of the image-processing workflow.
- The numerical output may be persisted to a file in a future implementation.
- Further details about individual values will be added as their implementation and meaning are investigated.