# Application Output Format

## 1. Overview

The batch image-processing workflow produces two outputs:

1. **CSV descriptor dataset:** one Fourier-domain descriptor vector for each processed image.
2. **Numerical output:** one interquartile-range (IQR) value per processed image, currently printed to the terminal.

### 1.1 Command-line interface

```
main <input_file_path> <output_path> [descriptor_file_name.csv]
```

| Argument | Description |
|---|---|
| `<input_file_path>` | Path to a text file containing one image path per line. Images are processed in dataset order; CSV rows and the `IQR for image <i>` lines follow that order (0-based). The file must exist and be a regular file. |
| `<output_path>` | Output directory for the descriptor CSV. Missing parent directories are created automatically. |
| `[descriptor_file_name.csv]` | Optional name for the descriptor CSV. If omitted, the input file's basename (without its extension) is used with a `.csv` extension. For example, `images/list.txt` produces `output_path/list.csv`. |

The descriptor CSV is written to `<output_path>/<descriptor_file_name.csv>`. The writer first creates a temporary file at that location with a `.tmp` suffix, writes the complete dataset, then renames it to the final CSV name after a successful write. If writing fails, it attempts to remove the temporary file.

The command exits with status `0` on success and a nonzero status if argument validation, image processing, or CSV writing fails.

## 2. CSV Output

### 2.1 Structure

The CSV file, saved at the path determined by the command-line arguments above, contains one row per processed image. The first row is a header consisting of sequential integer column identifiers, starting at `0` and ending at `N`.

| Property | Description |
|---|---|
| Format | CSV (comma-separated values) |
| Header | Sequential integer column identifiers (`0` to `N`) |
| Rows | One row per processed image |
| Columns | Descriptor length; determined by the radial-vector sampling geometry |
| Data type | `double` |
| Content | Radially sampled and aggregated values from the normalized logarithmic Fourier-magnitude spectrum |
| Row identity | Row `k` (after the header) is the `k`-th image in the input dataset. The CSV contains no image identifier column. |
| Units | Dimensionless. Values derive from the min-max-normalized `ln(1 + magnitude)` spectrum. |

### 2.2 Meaning of a cell

Each data row is the descriptor calculated for one image. Each cell at column index `i` is the value `D[i]` produced by `SampleFunctionBase::computeSampleFunction()`.

The current calculation proceeds as follows:

1. **Preprocess the image.** Convert the BGR image to grayscale, resize it using `resizeFactor` (default `0.5`), and apply CLAHE using OpenCV's default CLAHE parameters. Although `claheClipLimit` and `claheTilesGridSize` are present in the configuration, they are not currently passed to `cv::createCLAHE()`.

2. **Calculate the Fourier spectrum.** Pad the resized image with zeros to a square whose side is the larger of the resized width and height. Calculate the 2D discrete Fourier transform, take the magnitude of each complex coefficient, and apply the natural logarithm `ln(1 + magnitude)`. Shift the zero-frequency component to the center and min-max normalize the spectrum to `[0, 1]`.

3. **Create radial masks.** Draw one-pixel-wide lines from the spectrum center for the configured angles. With the default `angleStep = 5°` and `maxAngle = 110°`, the angles are `0°, 5°, 10°, ..., 110°` (23 masks).

4. **Make the radial index vectors equal in length.** Collect the nonzero pixel positions from each mask, find the shortest vector, and truncate every other vector to that length.

5. **Mask and aggregate the spectrum.** Apply every radial mask to the spectrum. The current implementation then iterates over every radial index vector and every masked spectrum, adding the sampled values at each position. Each resulting vector element is divided by the number of radial vectors.

In the current implementation, the aggregation in step 5 is a cross-product of all radial index vectors with all masked spectra. It does **not** pair each index vector only with the spectrum masked by the corresponding radial mask. Therefore, the descriptor should be understood as the output of this implemented aggregation, rather than as a simple average of corresponding samples along the radial lines.

### 2.3 How the header endpoint `N` is determined

The CSV writer does not calculate `N` from the kurtosis analysis or directly from the configured number of radial vectors.

The dimension is determined earlier in `SampleFunction::runBatchFFT()`:

- `getFinalSpectrumSize(images[0])` returns `max(original image rows, original image columns) / 2`.
- That value is passed to `generateRadialVectors(n)`, which creates square radial masks of size `n × n`.
- The radial masks are rasterized, their nonzero pixel positions are collected, and the shortest resulting vector determines the common descriptor length.
- `computeSampleFunction()` returns a descriptor with that common length.
- `CSVWriter::writeFFTDescriptorDataset()` creates a header of `data[0].size()` integers using `std::iota`, starting at zero.

Consequently:

$$
\text{number of CSV columns} = \text{descriptor length}
$$

$$
N = \text{descriptor length} - 1
$$

The exact value of `N` depends on the input image dimensions and the rasterized radial-line lengths. With the default resize factor of `0.5`, the mask dimension is intended to correspond to the side length of the square-padded Fourier spectrum. The implementation uses the first image to generate masks and reuses them for the batch, so it assumes compatible image dimensions (and a resize factor consistent with the `/ 2` calculation).

**Configuration note:** `numRadialVectors` (default `22` in `config.ini`, and printed at startup) is not used by `generateRadialVectors()`, which loops from `0` through `maxAngle` inclusive in increments of `angleStep`. With the defaults, this produces 23 masks. The value is also off by one: `setMaxAngle()` recomputes it as `(maxAngle - angleStep) / angleStep + 1`, which is 22 for the defaults. Treat it as informational only.

## 3. Numerical Output (IQR)

### 3.1 Structure

After generating all descriptor vectors, the batch workflow performs a separate statistical analysis. It currently prints one IQR value for each image to standard output; these values are not written to the CSV.

| Property | Description |
|---|---|
| Format | `std::vector<double>` |
| Number of values | One per processed image |
| Content | IQR of a selected suffix of that image's normalized descriptor |
| Storage | Currently printed to the terminal; not persisted to a file |

### 3.2 Calculation performed by the current implementation

1. **Normalize each descriptor.** For each image descriptor `D`, calculate `p[i] = D[i] / sum(D)`. These normalized vectors are used for the statistical analysis; the original descriptor vectors written to CSV are not replaced by the normalized vectors.

2. **Calculate excess kurtosis for suffixes.** For each suffix beginning at index `c`, calculate excess kurtosis for each image's normalized descriptor from `c` to the end. The implementation uses the population central moments:

$$
K = \frac{\mu_4}{\mu_2^2} - 3,
\qquad
\mu_r = \frac{1}{n}\sum_{i=1}^{n}(x_i-\bar{x})^r
$$

where `x` is the selected suffix and `n` is its length.
3. **Select a suffix index.** For each entry in the kurtosis results, calculate the range `maximum kurtosis - minimum kurtosis`. Skip a range if its minimum or maximum is negative. Select the suffix index with the largest range that exceeds `minIqrValue` (default in the supplied `config.ini`: `1e-32`). If no range exceeds the threshold, the selected crop index remains `0`.

4. **Calculate IQR per image.** Take the normalized descriptor suffix beginning at the selected crop index, sort its values, calculate `Q1` and `Q3` using the position formulas below with linear interpolation, and return `Q3 - Q1`.

$$
P_1 = \frac{n+3}{4}, \qquad P_3 = \frac{3n+1}{4}, \qquad IQR = Q_3-Q_1
$$

The output is printed as `IQR for image <index>: <value>`.

### 3.3 Current example

Running the end-to-end command from CI at commit `bea332b` with the default `config.ini`, on `1.png` to `10.png` of the `airplane/shrinking_kernel` dataset (built with OpenCV 4.6), prints the following values. The resulting CSV has 11 lines (a header plus 10 images) and 277 columns, so `N = 276` for this dataset. Values may vary slightly with the OpenCV version.

| Image index | IQR |
|---:|---:|
| 0 | 0.000259451 |
| 1 | 0.000266746 |
| 2 | 0.000268924 |
| 3 | 0.000275972 |
| 4 | 0.000283953 |
| 5 | 0.000281394 |
| 6 | 0.000278793 |
| 7 | 0.000299168 |
| 8 | 0.000298016 |
| 9 | 0.000342705 |

These are example outputs from the documented dataset, not guaranteed values for other datasets or configurations.

## 4. Implementation Notes and Caveats

The descriptions above document what the supplied code currently does. The following implementation details may affect the results and should be reviewed before treating the output as a finalized algorithm specification:

- **Kurtosis accumulation:** In `computeKurtosisAllCropSizes()`, `tmpKurtosis` is declared outside the suffix loop and is not cleared after each suffix. Consequently, each subsequent entry in `kurtosisArray` contains the kurtosis values accumulated for earlier suffixes as well as the current suffix. `findMaximumRange()` therefore does not compare only the images' kurtosis values for the corresponding suffix. Because `findMaximumRange()` skips any row whose minimum or maximum is negative, a single negative kurtosis value in an early suffix also disqualifies every later suffix. Clearing `tmpKurtosis` for each suffix changes the selected crop (258 to 73 of 277 on `airplane/shrinking_kernel`) and the IQR values, so this is a behavior change that needs a decision (see Section 5), not a safe fix.

- **Radial aggregation:** `processRadialVectors()` iterates over every index vector and every masked spectrum. This is the cross-product aggregation described in Section 2.2, not a one-to-one pairing of radial vectors and their masks.

- **Coordinate ordering:** While collecting mask pixels, the code scans row `i` and column `j` but stores `cv::Point(i, j)`. OpenCV's `Point` convention is `(x, y)` (column, row), and `Mat::at(Point)` interprets the point accordingly. This means the stored coordinates are transposed relative to the row/column scan.

- **Batch dimensions:** The masks are generated once from `images[0]` and reused for all images. The code therefore assumes all processed images produce compatible spectrum dimensions.

- **Spectrum sizing:** `getFinalSpectrumSize()` divides the original image's maximum dimension by two, while the actual resize uses the configurable `resizeFactor`. The sizing calculation is consistent with the default factor of `0.5`, but may not be consistent if that factor is changed.

- **Kurtosis edge cases:** The moment-based kurtosis calculation divides by the square of the second central moment. Constant or otherwise degenerate suffixes can therefore cause division by zero or non-finite results. The IQR implementation also assumes the selected suffix has enough values for its quartile indexing.

## 5. Open questions

These points are not decided by the current code and need an explicit decision before this document can be treated as a specification:

1. **Public result:** Is the system output the CSV descriptor, the IQR value, or both?
2. **IQR delivery:** Should the IQR values be written to a file (with an image identifier) instead of only printed to the terminal?
3. **Kurtosis accumulation:** Is the accumulation of `tmpKurtosis` across suffixes intended, or a bug? Fixing it changes both the selected crop and the IQR values.
4. **Batch dependence:** The crop is selected from batch-wide kurtosis values, so an image's IQR depends on the other images in the batch. Is this intended?
5. **Cross-product aggregation:** Is aggregating every radial index vector with every masked spectrum (Section 2.2, step 5) intended, or should each vector be paired with its own mask?
6. **Coordinate ordering:** Is storing `cv::Point(i, j)` for a row/column scan (transposed coordinates) intended?
