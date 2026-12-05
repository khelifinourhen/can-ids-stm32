# ==== Colab : extraire SEULEMENT les blocs de test (petits fichiers à télécharger) ====
from google.colab import drive, files
drive.mount("/content/drive")
import json, zipfile
from pathlib import Path

ROOT  = Path("/content/drive/MyDrive/CAN_IDS_Project")
QUICK = False          # True = 20 000 trames par bloc (~1 Mo par fichier) ; False = blocs complets

cfg = json.load(open(ROOT / "export_stm32" / "config.json", encoding="utf-8"))
n_blocks = cfg.get("n_blocks", 20)
out = Path("/content/can_test_blocks.zip")
with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED) as zf:
    for capture, rngs in cfg["replay_test_ranges"].items():
        src = next((ROOT / "raw").rglob(capture), None)
        if src is None:
            print("introuvable :", capture); continue
        lines = open(src, encoding="utf-8", errors="replace").read().splitlines()
        total = len(lines)
        for s, e in rngs:
            k = int(round(s * n_blocks))
            a, b = int(total * s), int(total * e)
            if QUICK:
                b = min(b, a + 20000)
            chunk = lines[max(a - 1, 0):b]          # 1 ligne avant le bloc : sert au calcul de dt
            name = f"{Path(capture).stem}__b{k}{Path(capture).suffix}"
            zf.writestr(name, "\n".join(chunk) + "\n")
            print(f"{name:32s} {len(chunk) - 1:>8,} trames")
print(f"\n{out.name} : {out.stat().st_size / 2**20:.1f} Mo")
files.download(str(out))
