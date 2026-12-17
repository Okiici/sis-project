#!/usr/bin/env bash
# Güvenli çalışma modu:
# -e: Herhangi bir komut hata verirse betiği hemen durdur
# -u: Tanımlı olmayan boş değişken kullanılırsa hata ver
# -o pipefail: Boru (|) zincirindeki herhangi bir hata yakalansın
set -euo pipefail

echo "[INFO] SIS başlatma betiği iskeleti hazır."
