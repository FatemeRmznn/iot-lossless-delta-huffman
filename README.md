# Lossless Compression Algorithms for IoT Sensor Data

A hands-on implementation and evaluation project exploring lossless compression techniques for time-series sensor data in resource-constrained IoT environments.

The repository contains Python-based experiments, algorithm implementations, and embedded-system-oriented work related to reducing the storage and communication overhead of sensor telemetry while preserving exact data reconstruction.

> **Project scope:** This is an implementation-focused repository for experimenting with and comparing compression algorithms. It is maintained independently of any research paper or publication.

## Overview

IoT devices continuously generate sensor readings that may need to be stored, processed, or transmitted over bandwidth- and memory-constrained networks.

Lossless compression can reduce the amount of data that needs to be handled without sacrificing the original integer-valued measurements.

This project explores different approaches to this problem, including:

- **Delta Encoding** – representing consecutive samples by their differences.
- **Run-Length Encoding (RLE)** – encoding consecutive repetitions of the same value.
- **Bit Packing** – storing integer values using a selected number of bits.
- **Huffman Coding** – assigning variable-length codes based on symbol frequencies.
- **Truncated Static Huffman Coding** – limiting the codebook to the most frequent symbols and handling other values through an escape mechanism.
- **Dynamic Bit Packing (BDC)** – exploring adaptive bit-packing strategies for time-series data.

The implementations are intended to support experimentation, comparison, and further development. Not every technique is necessarily suitable for every dataset or hardware configuration.

## Repository Structure

```text
iot-lossless-delta-huffman/
│
├── C code/
│   └── Embedded C implementation files
│
├── artifacts/
│   └── Experimental outputs and generated results
│
├── assets/
│   └── Project images and visual materials
│
├── docs/
│   └── Project documentation
│
├── proteus/
│   └── Proteus simulation files
│
├── 01_preprocess_and_train.ipynb
├── 02_evaluation_and_baselines.ipynb
├── 03_ber_and_summary.ipynb
│
├── LICENSE
└── README.md
```

## Experimental Workflow

The project follows a modular workflow:

1. **Data preprocessing**  
   Load sensor measurements, validate records, prepare time-series samples, and generate the representations required by the compression algorithms.

2. **Algorithm implementation**  
   Implement compression and decompression procedures for the selected techniques.

3. **Evaluation**  
   Compare compressed data sizes and calculate compression-related metrics.

4. **Reconstruction verification**  
   Decode the compressed representation and verify whether the original integer-valued input can be recovered exactly.

5. **Embedded-system exploration**  
   Explore implementation considerations for resource-constrained microcontrollers.

## Evaluation Metrics

The experiments can use the following metrics to characterize compression performance:

| Metric | Description |
|---|---|
| Original Size | Size of the uncompressed input representation |
| Compressed Size | Size of the encoded representation |
| Compression Ratio | Original size divided by compressed size |
| Space Saving | Percentage reduction in storage size |
| Reconstruction Accuracy | Whether decompression exactly recovers the original input |
| Escape Rate | Frequency of symbols encoded through the escape mechanism, where applicable |

For a fair comparison, the encoded size should account for the necessary information required for decoding, including baselines, codebooks, headers, and other metadata where applicable.

## Dataset

The initial experiments use temperature measurements from the **Intel Berkeley Research Lab Sensor Dataset**.

The dataset provides real-world sensor readings that can be used to investigate temporal patterns and evaluate lossless compression techniques.

Additional datasets may be introduced as the project develops.

## Tools and Technologies

- Python
- NumPy
- Jupyter Notebook
- Google Colab
- C
- AVR-oriented embedded development tools
- Proteus (for hardware simulation experiments)

## Getting Started

The Python experiments are organized as Jupyter notebooks.

### Option 1: Google Colab

1. Open the repository on GitHub.
2. Select the notebook you want to explore.
3. Open it in Google Colab.
4. Provide the required dataset files.
5. Run the notebook cells in order.

### Option 2: Run Locally

Clone the repository:

```bash
git clone https://github.com/FatemeRmznn/iot-lossless-delta-huffman.git
cd iot-lossless-delta-huffman
```

Install the main Python dependencies:

```bash
pip install numpy pandas matplotlib jupyter
```

Start Jupyter:

```bash
jupyter notebook
```

Open the notebook you want to run and follow its execution order. Some experiments may require additional dependencies or input files.

## Project Status

This repository is an evolving collection of implementations and experiments.

The current focus is on:

- Implementing lossless compression algorithms.
- Verifying exact reconstruction after decompression.
- Comparing storage requirements across different techniques.
- Exploring practical implementation constraints for IoT edge devices.
- Improving reproducibility and documentation.

Experimental results should be interpreted in the context of their dataset, implementation, and storage-format assumptions. Performance on a particular dataset does not necessarily generalize to other sensor streams or hardware platforms.

## Scope and Limitations

This repository is intended for educational, experimental, and implementation purposes.

It does not claim that one compression algorithm is universally superior to the others. Compression performance depends on the statistical properties of the input data, encoding overhead, implementation details, and hardware constraints.

Embedded-system feasibility should be distinguished from actual on-device measurements. Memory usage, execution time, and energy consumption require appropriate hardware-level validation.

## Future Work

Potential directions for further development include:

- Adding more lossless compression algorithms.
- Improving encoder and decoder implementations.
- Testing on additional sensor datasets.
- Standardizing the binary formats used by different algorithms.
- Evaluating memory and computational requirements on embedded platforms.
- Improving automated testing and reproducibility.

## License

This project is distributed under the **MIT License**. See the [LICENSE](LICENSE) file for details.

## Author

**Fatemeh Ramazanian**

GitHub: [@FatemeRmznn](https://github.com/FatemeRmznn)
