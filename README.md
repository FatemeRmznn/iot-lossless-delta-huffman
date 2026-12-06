# Memory-Bounded Lossless Data Compression Pipeline for IoT Edge Nodes

Reproducible Google Colab pipeline for lossless telemetry compression combining first-order delta encoding with a truncated static Huffman codebook (`Top-K = 32`) and a reserved escape symbol (`ESC = 32767`) backed by a raw 16-bit delta fallback.

## Repository Structure

* `01_preprocess_and_train.ipynb` — Loads and filters ambient temperature samples ($0^\circ\text{C}$ to $50^\circ\text{C}$, scaled by $100$ into $[0, 5000]$) from Sensor 1 of the Intel Berkeley Research Lab dataset and the `HomeC` smart home dataset, applies a leak-free chronological `70/30` split on Intel Sensor 1, constructs the static `Top-K = 32` codebook (33 entries including `ESC = 32767`) strictly from the training split, and saves `train_bundle.pkl`.
* `02_evaluation_and_baselines.ipynb` — Verifies exact lossless round-trip reconstruction and compares the proposed `Top-K = 32 + ESC` scheme against `Raw 16-bit`, `Delta-Only`, `RLE (Deltas)`, and `Full Static Huffman` (712 symbols including `ESC`) across the held-out Intel Sensor 1 test split and `HomeC`.
* `03_ber_and_summary.ipynb` — Simulates channel bit errors (`BER`) with periodic resynchronization intervals (`M`), computes reconstruction `MAE` and `RMSE` in degrees Celsius, and prints the final dataset and compression summary metrics.
* `train_bundle.pkl` — Serialized preprocessing and training bundle containing the `Top-K = 32` static Huffman codebook, escape symbol configuration, and prepared dataset splits/deltas.

## Key Summary Metrics

### Intel Berkeley Research Lab — Sensor 1
* **Samples & Split:** `36,568` total valid samples (`25,597` train / `10,971` test, yielding `10,970` test deltas).
* **Test Zero-Delta Frequency:** `28.45%` (`3,121 / 10,970`).
* **Proposed (`Top-K = 32 + ESC`) Test Performance:** `4.51x` compression ratio (`CR`), `77.83%` size reduction (`SR`), `0.97%` `ESC` rate, and `Lossless = True`.

### HomeC Dataset (`temperature`)
* **Samples & Deltas:** `233,702` valid samples (`233,701` deltas).
* **Zero-Delta Frequency:** `98.28%` (`229,684 / 233,701`).
* **Proposed (`Top-K = 32 + ESC`) Performance:** `7.02x` compression ratio (`CR`), `85.75%` size reduction (`SR`), `1.49%` `ESC` rate, and `Lossless = True`.

## Usage in Google Colab

1. Upload the required dataset files (`data.txt` for Intel Sensor 1 and `HomeC.csv` for HomeC) to your working directory or Google Drive.
2. Run the notebooks in order:
   * `01_preprocess_and_train.ipynb`
   * `02_evaluation_and_baselines.ipynb`
   * `03_ber_and_summary.ipynb`
3. Keep `train_bundle.pkl` available across the active runtime (or mount Google Drive for persistent storage across sessions).

4. ## Hardware Simulation (ATmega32 @ 8MHz)

![Proteus ATmega32 Simulation](assets/proteus_atmega32.png)
