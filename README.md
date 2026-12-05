# CAN Bus Intrusion Detection on an STM32F407

A small INT8 1D-CNN that detects attacks on a car's CAN bus (DoS, fuzzy, spoofing gear / RPM). It runs on an **STM32F407G-DISC1** (Cortex-M4F, 168 MHz) through X-CUBE-AI. The model was trained in Google Colab on the HCRL **Car-Hacking Dataset**, then tested on the board by replaying recorded CAN traffic over USB.

![STM32F407G-DISC1 used in this project](docs/img/board.png)

## Results (measured on the board)

| Metric | Value |
|---|---|
| F1-score, 15 test blocks (DoS, Fuzzy, Gear, RPM) | **0.9991 – 1.0000** |
| False alarms on normal traffic | **1 / 18,530** windows |
| Board vs. notebook (same windows) | ΔF1 ≤ 0.0003 |
| Throughput, Debug build (-O0) | ~4,100 frames/s, no frame lost |
| Model size | 3,137 parameters · 27.6 KiB flash · 8.1 KiB RAM |
| Whole firmware | ~67 KB flash · ~34 KB RAM |

Not measured yet: the exact inference time per window. The firmware already counts it in the DWT cycle counter (`canids_cycles`, divide by 168 to get µs).

These results come from **replayed dataset traffic**, sent from a PC over USB. The board has not been tested on a live vehicle CAN bus yet (see *Limitations*).

## How it works

```
Car-Hacking CSV ──(PC: replay)──► USB CDC (CN5) ──► STM32F407
                                                     │ features per frame (21 values)
                                                     │ sliding window 32 frames, stride 8
                                                     │ INT8 1D-CNN (X-CUBE-AI)
                                                     ▼
                                      result line to the PC  +  red LED on alert
```

![Firmware data path](docs/img/architecture.png)

**Features per frame (21):** 11 CAN ID bits, DLC/8, 8 data bytes/255, log1p(Δt in ms)/5.
**Model:** Conv1D(16) → Conv1D(32) → MaxPool → Dense(16) → sigmoid; INT8 TFLite; decision threshold 0.35 (chosen on validation).
**Data split:** labels are per frame (the R/T flag). Attacks are missing from the end of each file, so each file is cut into 20 blocks of 5 %, and the validation and test blocks are drawn from blocks that contain attacks. This avoids a test set with no attacks.

## Repository layout

```
notebook/   CAN_IDS_full_pipeline.ipynb   Colab: data prep, training, INT8 export, reference metrics
firmware/   Core/Src, Core/Inc            user code to drop into a CubeIDE project (see INTEGRATION.md)
tools/      diag_usb.py                   quick check: 100 frames → 9 result lines
            replay_can.py                 replay one block to the board
            run_all_tests.py              all test blocks + comparison with the notebook
            colab_export_blocks.py        Colab cell that exports only the test blocks
docs/img/   board photo, architecture, screenshots of the board test runs
```

## Reproduce

1. **Train.** Download the [Car-Hacking Dataset](https://ocslab.hksecurity.net/Datasets/car-hacking-dataset) into Google Drive and run `notebook/CAN_IDS_full_pipeline.ipynb` in Colab. It writes `can_ids_int8.tflite`, `config.json` and `board_reference_metrics.csv`.
2. **Firmware.** Create a CubeIDE project for the STM32F407G-DISC1, add the model with X-CUBE-AI (network name `network`), then follow [firmware/INTEGRATION.md](firmware/INTEGRATION.md).
3. **Test.** Plug the micro-USB cable into **CN5** (the ST-LINK virtual COM port is not wired on this board) and run:
   ```
   pip install pyserial numpy
   python tools/diag_usb.py --port COM15
   python tools/run_all_tests.py --port COM15 --data <dataset folder>
   ```

The dataset, trained model files and generated X-CUBE-AI code are not stored in this repository.

## Limitations and next steps

- Tested on replayed traffic only. Next step: a CAN transceiver (e.g. SN65HVD230) on CAN1 and a test on a real bus or a CAN simulator.
- Measure inference time in a Release (-O2) build.
- Check how the model generalises to other vehicles and to unseen attack types.

## Tools

STM32CubeIDE · STM32CubeMX · X-CUBE-AI 10.2 · TensorFlow / TFLite · Google Colab · Python (pyserial, numpy)
