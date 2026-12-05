"""Quick USB check: sends 100 CAN frames to the board and prints EVERYTHING it answers.
    python diag_usb.py --port COM15
Expected: 'ready' (if just reset), then 9 lines 'W,...'  ->  (100 - 32) // 8 + 1 = 9
"""
import argparse, struct, time
import serial

ap = argparse.ArgumentParser(); ap.add_argument("--port", required=True); a = ap.parse_args()
ser = serial.Serial(a.port, 115200, timeout=0.2)
print("listening 2 s ..."); t = time.time()
while time.time() - t < 2:
    d = ser.read(4096)
    if d: print("board:", d.decode(errors="replace").rstrip())
pk = b"".join(struct.pack("<BBHB8sIB", 0xA5, 0x5A, 0x316, 8, bytes([5, 33, 104, 9, 33, 33, 0, 111]),
                          500, 0) for _ in range(100))
ser.write(pk); print("sent 100 frames, waiting 3 s ...")
t, n = time.time(), 0
while time.time() - t < 3:
    d = ser.read(4096)
    if d:
        txt = d.decode(errors="replace")
        n += txt.count("W,")
        print("board:", txt.rstrip())
print(f"\nW lines received: {n} (expected 9)")
ser.close()
