"""Replay a Car-Hacking CSV to the STM32 over the ST-LINK virtual COM port and
compute window-level metrics from the board's answers.

    python replay_can.py --port COM5 --csv DoS_dataset.csv --start_frac 0.3 --end_frac 0.35 --max_frames 0
    (Linux: --port /dev/ttyACM0)

Replay ONE test block at a time: take --start_frac / --end_frac from
board_reference_metrics.csv (written by CAN_IDS_full_pipeline.ipynb) and press
the board's reset button between two replays.
"""
import argparse
import struct
import time

import serial  # pip install pyserial


def frames(path, skip, stop, max_frames):
    prev_ts = None
    n = 0
    with open(path) as f:
        for i, line in enumerate(f):
            p = line.strip().split(",")
            if len(p) < 4:
                continue
            try:
                ts = float(p[0])
                can_id = int(p[1], 16)
                dlc = int(p[2])
                data = [int(b, 16) for b in p[3:3 + dlc]]
            except ValueError:
                continue
            dt = 0.0 if prev_ts is None else max(ts - prev_ts, 0.0)
            prev_ts = ts
            if i < skip:
                continue
            if i >= stop:
                return
            if max_frames and n >= max_frames:
                return
            n += 1
            data += [0] * (8 - len(data))
            label = 1 if p[-1].strip() == "T" else 0
            yield struct.pack("<BBHB8sIB", 0xA5, 0x5A, can_id, dlc,
                              bytes(data[:8]), min(int(round(dt * 1e6)), 0xFFFFFFFF), label)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--port", required=True)
    ap.add_argument("--baud", type=int, default=921600)
    ap.add_argument("--csv", required=True)
    ap.add_argument("--start_frac", type=float, required=True)
    ap.add_argument("--end_frac", type=float, default=1.0)
    ap.add_argument("--max_frames", type=int, default=0)       # 0 = no limit
    a = ap.parse_args()

    with open(a.csv) as f:
        total = sum(1 for _ in f)
    skip, stop = int(total * a.start_frac), int(total * a.end_frac)
    print(f"{total} lines, replaying lines {skip} .. {stop - 1}")

    ser = serial.Serial(a.port, a.baud, timeout=0)
    tp = fp = tn = fn = 0
    rx = b""
    sent = 0

    def drain():
        nonlocal rx, tp, fp, tn, fn
        rx += ser.read(65536)
        *lines, rx = rx.split(b"\n")
        for ln in lines:
            t = ln.decode(errors="ignore").split(",")
            if len(t) == 5 and t[0] == "W":
                pred, lab = int(t[3]), int(t[4])
                tp += pred and lab
                fp += pred and not lab
                tn += (not pred) and (not lab)
                fn += (not pred) and lab

    batch = []
    for pkt in frames(a.csv, skip, stop, a.max_frames):
        batch.append(pkt)
        if len(batch) == 256:
            ser.write(b"".join(batch)); sent += len(batch); batch = []
            time.sleep(0.06)          # ~4300 frames/s: below the 921600-baud UART (~5100 frames/s)
            drain()
    if batch:
        ser.write(b"".join(batch)); sent += len(batch)
    time.sleep(1.0)
    drain()

    n = tp + fp + tn + fn
    prec = tp / (tp + fp) if tp + fp else 0.0
    rec = tp / (tp + fn) if tp + fn else 0.0
    f1 = 2 * prec * rec / (prec + rec) if prec + rec else 0.0
    expected = max((sent - 32) // 8 + 1, 0)
    print(f"frames sent: {sent}, windows answered: {n} (expected {expected}"
          f"{'' if n == expected else ' -> frames LOST: slow down the replay'})")
    print(f"TP={tp} FP={fp} TN={tn} FN={fn}")
    print(f"precision={prec:.4f} recall={rec:.4f} F1={f1:.4f}")


if __name__ == "__main__":
    main()
