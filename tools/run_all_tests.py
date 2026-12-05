"""Run ALL the board tests in one command and compare with the notebook.

    1. Press the board's RESET button (black).
    2. python run_all_tests.py --port COM15 --data ..\\data --quick      (~2 min, 20 000 frames per block)
       python run_all_tests.py --port COM15 --data ..\\data              (full test blocks, ~15-20 min)

Needs, in the same folder as this script (or give --config / --ref):
    config.json                    (from the notebook export)
    board_reference_metrics.csv    (from the notebook export)
and, in --data: DoS_dataset.csv, Fuzzy_dataset.csv, gear_dataset.csv,
RPM_dataset.csv, normal_run_data.txt (only the ones you have are tested).

Writes results_board.csv and results_board.md (table ready for the report).
"""
import argparse
import csv
import json
import os
import queue
import re
import struct
import sys
import threading
import time

NORMAL_RE = re.compile(r"Timestamp:\s*([0-9.]+)\s+ID:\s*([0-9a-fA-F]+)\s+\S+\s+DLC:\s*(\d+)\s*(.*)")
WINDOW, STRIDE = 32, 8


# ----------------------------------------------------------------- frames
def parse_line(line, txt):
    line = line.strip()
    if not line:
        return None
    try:
        if txt:
            m = NORMAL_RE.match(line)
            if not m:
                return None
            t, i, d, rest = m.groups()
            n, toks, flag = int(d), rest.split(), "R"
        else:
            p = line.split(",")
            if len(p) < 4:
                return None
            t, i, n, flag = p[0], p[1], int(p[2]), p[-1].strip()
            toks = p[3:-1]
            if flag not in ("R", "T") or len(toks) != n:
                return None
        cid = int(i, 16)
        data = [int(x, 16) for x in toks[:n]]
        if cid > 0x7FF or not 0 <= n <= 8 or any(v > 255 for v in data):
            return None
        return float(t), cid, n, data, 1 if flag == "T" else 0
    except ValueError:
        return None


def block_packets(path, start_frac, end_frac, max_frames, block_file=False):
    """Packets of one test block. dt is computed from the previous VALID frame
    of the whole file, exactly like the notebook.
    block_file=True: the file holds only this block (made by the Colab cell), its
    first line is the frame just before the block and is used only for dt."""
    txt = path.lower().endswith(".txt")
    if block_file:
        a, b = 1, float("inf")
    else:
        with open(path, "r", errors="replace") as f:
            total = sum(1 for _ in f)
        a, b = int(total * start_frac), int(total * end_frac)
    out, prev_ts = [], None
    with open(path, "r", errors="replace") as f:
        for i, line in enumerate(f):
            if i >= b or (max_frames and len(out) >= max_frames):
                break
            r = parse_line(line, txt)
            if r is None:
                continue
            ts, cid, n, data, lab = r
            dt = 0.0 if prev_ts is None else max(ts - prev_ts, 0.0)
            prev_ts = ts
            if i < a:
                continue
            data = data + [0] * (8 - len(data))
            out.append(struct.pack("<BBHB8sIB", 0xA5, 0x5A, cid, n, bytes(data),
                                   min(int(round(dt * 1e6)), 0xFFFFFFFF), lab))
    return out


# ------------------------------------------------------------------ board
class Reader(threading.Thread):
    """Reads the board's lines continuously so the board never waits on USB."""
    def __init__(self, ser):
        super().__init__(daemon=True)
        self.ser, self.q, self.stop = ser, queue.Queue(), False

    def run(self):
        buf = b""
        while not self.stop:
            chunk = self.ser.read(4096)
            if not chunk:
                continue
            buf += chunk
            *lines, buf = buf.split(b"\n")
            for ln in lines:
                self.q.put(ln.decode(errors="ignore").strip())


def find_file(folder, name):
    """Look for the dataset file in the folder and all its sub-folders (case-insensitive)."""
    for root, _, files in os.walk(folder):
        for f in files:
            if f.lower() == name.lower():
                return os.path.join(root, f)
    return None


def metrics(tp, fp, tn, fn):
    pr = tp / (tp + fp) if tp + fp else 0.0
    rc = tp / (tp + fn) if tp + fn else 0.0
    f1 = 2 * pr * rc / (pr + rc) if pr + rc else 0.0
    fpr = fp / (fp + tn) if fp + tn else 0.0
    return pr, rc, f1, fpr


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    ap = argparse.ArgumentParser()
    ap.add_argument("--port", required=True)
    ap.add_argument("--data", default=".", help="folder with the dataset files")
    ap.add_argument("--config", default=os.path.join(here, "config.json"))
    ap.add_argument("--ref", default=os.path.join(here, "board_reference_metrics.csv"))
    ap.add_argument("--quick", action="store_true", help="only 20 000 frames per block")
    ap.add_argument("--max_frames", type=int, default=0)
    ap.add_argument("--only", default="", help="e.g. gear,RPM,normal : test only these files")
    a = ap.parse_args()
    max_frames = 20000 if a.quick else a.max_frames

    import serial  # pip install pyserial

    cfg = json.load(open(a.config, encoding="utf-8"))
    ranges = cfg["replay_test_ranges"]
    ref = {}
    if os.path.exists(a.ref):
        with open(a.ref, encoding="utf-8-sig") as f:
            for r in csv.DictReader(f):
                ref[(r["capture"], round(float(r["--start_frac"]), 4))] = float(r["F1"]), float(r["taux FP"])

    ser = serial.Serial(a.port, 115200, timeout=0.05)
    rd = Reader(ser); rd.start()

    print("Waiting for 'ready' from the board (press RESET if it does not come)...")
    t0 = time.time()
    while True:
        try:
            if rd.q.get(timeout=0.5) == "ready":
                break
        except queue.Empty:
            pass
        if time.time() - t0 > 15:
            sys.exit("No 'ready' received: press RESET on the board, then run this script again.")
    while not rd.q.empty():
        rd.q.get()
    print("Board ready.\n")

    rows, sent_total, win_total = [], 0, 0
    only = [x.strip().lower() for x in a.only.split(",") if x.strip()]
    for capture, rngs in ranges.items():
        if only and not any(o in capture.lower() for o in only):
            continue
        n_blocks = cfg.get("n_blocks", 20)
        stem, ext = os.path.splitext(capture)
        full = find_file(a.data, capture)
        for s, e in rngs:
            k = int(round(s * n_blocks))
            bfile = find_file(a.data, f"{stem}__b{k}{ext}")     # small file from Colab
            if bfile:
                pk = block_packets(bfile, s, e, max_frames, block_file=True)
            elif full:
                pk = block_packets(full, s, e, max_frames)
            else:
                print(f"-- {capture} block {k}: not found in {os.path.abspath(a.data)}, skipped")
                continue
            tp = fp = tn = fn = alerts = 0
            # the board keeps its 32-frame window between blocks: the first windows of a
            # block still contain frames of the previous block -> not counted
            skip = (WINDOW + STRIDE - 1) // STRIDE if sent_total else 0
            t_start = time.time()
            for i in range(0, len(pk), 512):          # USB flow control: no sleep needed
                ser.write(b"".join(pk[i:i + 512]))
            sent_total += len(pk)
            expected_total = max((sent_total - WINDOW) // STRIDE + 1, 0)
            deadline = time.time() + 10
            while win_total < expected_total and time.time() < deadline:
                try:
                    ln = rd.q.get(timeout=0.5)
                except queue.Empty:
                    continue
                if ln.startswith("ALERT"):
                    alerts += 1
                    continue
                t = ln.split(",")
                if len(t) == 5 and t[0] == "W":
                    win_total += 1
                    if skip:
                        skip -= 1
                        continue
                    pred, lab = int(t[3]), int(t[4])
                    tp += pred and lab; fp += pred and not lab
                    tn += (not pred) and (not lab); fn += (not pred) and lab
                    deadline = time.time() + 10
            dur = time.time() - t_start
            pr, rc, f1, fpr = metrics(tp, fp, tn, fn)
            rf1, rfpr = ref.get((capture, round(s, 4)), (None, None))
            n_win = tp + fp + tn + fn
            ok = "OK" if win_total == expected_total else f"LOST {expected_total - win_total} windows"
            rows.append({"capture": capture, "block": f"{s:.2f}-{e:.2f}", "frames": len(pk),
                         "windows": n_win, "TP": tp, "FP": fp, "TN": tn, "FN": fn,
                         "precision": round(pr, 4), "recall": round(rc, 4), "F1_board": round(f1, 4),
                         "F1_notebook": rf1 if (rf1 is not None and not a.quick) else "",
                         "FP_rate": round(fpr, 5), "alerts": alerts,
                         "frames_per_s": round(len(pk) / dur) if dur else 0, "check": ok})
            r = rows[-1]
            f1_txt = f"{f1:.4f}" if tp + fn else "  n/a "      # no attack in this block
            print(f"{capture:22s} {r['block']}  frames {len(pk):>7,}  windows {n_win:>6,}  "
                  f"F1 {f1_txt}  FP-rate {fpr:.4%}  {r['frames_per_s']:>5} fr/s  {ok}"
                  + (f"   (notebook F1 {rf1:.4f})" if rf1 is not None and not a.quick else ""))
    rd.stop = True
    ser.close()

    if not rows:
        sys.exit("Nothing tested: check --data.")
    with open("results_board.csv", "w", newline="", encoding="utf-8") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0])); w.writeheader(); w.writerows(rows)
    cols = ["capture", "block", "frames", "TP", "FP", "TN", "FN", "F1_board", "F1_notebook", "FP_rate", "frames_per_s"]
    with open("results_board.md", "w", encoding="utf-8") as f:
        f.write("| " + " | ".join(cols) + " |\n|" + "---|" * len(cols) + "\n")
        for r in rows:
            f.write("| " + " | ".join(str(r[c]) for c in cols) + " |\n")
    print("\nSaved results_board.csv and results_board.md")
    if any(r["check"] != "OK" for r in rows):
        print("WARNING: some windows were lost (see 'check' column).")
    if a.quick:
        print("Quick mode: F1 is on 20 000 frames per block, not comparable with the notebook. "
              "Run without --quick for the final numbers.")


if __name__ == "__main__":
    main()
