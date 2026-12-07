# IoT Edge Telemetry Compression on ATmega32

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Target MCU](https://img.shields.io/badge/Microcontroller-ATmega32%20%40%201MHz%2F8MHz-orange.svg)](https://www.microchip.com/)
[![Simulation](https://img.shields.io/badge/Proteus-VSM-green.svg)](https://www.labcenter.com/)

A memory-bounded, low-power telemetry compression pipeline engineered for 8-bit AVR microcontrollers (`ATmega32`). The project evaluates temporal telemetry compression combining **first-order delta encoding**, **truncated static Huffman coding** ($Top\text{-}K=32$ with reserved $ESC=32767$), and hardware-constrained implementation on bare-metal systems.

---

## 📌 Features & Key Highlights

* **Memory-Bounded Design:** Designed to operate well within 8-bit MCU constraints ($< 20\%$ Flash, $< 15\%$ SRAM on ATmega32).
* **Deterministic Fallback:** Handles out-of-dictionary deltas using a reserved escape marker ($ESC = 32767$) followed by a 16-bit raw delta, preventing data corruption.
* **Multi-Dataset Evaluation:** Benchmark tested on the **Intel Berkeley Research Lab** temperature series and cross-evaluated on the **HomeC Smart Home** dataset.
* **Full Reproducibility:** Includes complete Google Colab analysis pipelines, AVR C code, assembly structures, and Proteus simulation schematics.

---

## 📊 Performance Benchmarks

| Metric / Dataset | Intel Lab Sensor 1 (Held-out Test) | HomeC Smart Home (Out-of-sample) |
| :--- | :--- | :--- |
| **Total Test Samples / Deltas** | 10,971 samples / 10,970 deltas | 233,702 samples / 233,701 deltas |
| **Compression Ratio (CR)** | **$4.51\times$** | **$7.02\times$** |
| **Payload Size Reduction (SR)** | **$77.83\%$** | **$85.75\%$** |
| **Zero-Delta Frequency** | $28.45\%$ ($3,121 / 10,970$) | $98.28\%$ ($229,684 / 233,701$) |
| **Escape ($ESC$) Hit Rate** | $0.97\%$ | $1.49\%$ |
| **Reconstruction Quality** | **Exact Lossless ($0.00$ error)** | **Exact Lossless ($0.00$ error)** |

<<<<<<< HEAD
---
=======
## Hardware Simulation (ATmega32 @ 8MHz)
>>
>>![Proteus ATmega32 Simulation](assets/proteus_atmega32.png)

## 🛠 Project Architecture & Repository Structure

```text
iot-lossless-delta-huffman/
├── asm/
│   ├── main.asm              # ATmega32 Assembly core logic & step routines
│   └── config.inc            # Pin definitions and timer/clock macros
├── hardware/
│   └── atmega32_compression.c# CodeVisionAVR implementation for C simulation
├── proteus/
│   └── 3dof_arm_sim.pdsprj   # Proteus VSM simulation workspace
├── docs/
│   ├── pinout_and_protocol.md # MCU Pinout mapping and frame spec
│   └── IoT_Lossless_Compression_ATmega32.pdf
├── .gitignore                # Filters build artifacts and Proteus backups
├── LICENSE                   # MIT License
└── README.md                 # Project Overview & Setup Guide
```

---

## 💻 Hardware & Simulation Specs

* **Microcontroller:** Microchip / Atmel `ATmega32`
* **Clock Frequencies:** `1 MHz` (Internal RC / Assembly Logic) & `8 MHz` (UART Telemetry Demo)
* **Toolchain:** AVR-GCC / CodeVisionAVR & Atmel Studio / Proteus VSM
* **Flash Utilization:** ~18.4% (5,984 Bytes of 32 KB)
* **SRAM Utilization:** ~12.9% (264 Bytes of 2 KB)

---

## 🚀 Quick Start & How to Run

### 1. Python Evaluation Notebooks
To run the data pre-processing, chronological 70/30 dictionary generation, and cross-dataset evaluations:
1. Navigate to the Google Colab link provided in the project documentation.
2. Load the dataset CSV files (`Intel Berkeley Lab` and `HomeC`).
3. Execute the cells to regenerate the $Top\text{-}K=32$ lookup tables (`huff_deltas`, `huff_codes`, `huff_lens`).

### 2. Microcontroller Simulation (Proteus)
1. Open `proteus/3dof_arm_sim.pdsprj` in Labcenter Proteus.
2. Compile `hardware/atmega32_compression.c` in CodeVisionAVR or assemble `asm/main.asm`.
3. Load the output `.hex` file into the `ATmega32` component properties.
4. Set the clock frequency (`1MHz` or `8MHz`) and start the interactive simulation.
5. View bit-packing output and compression metrics via the **Virtual Terminal**.

---

## 📜 License

Distributed under the **MIT License**. See `LICENSE` for more information.
