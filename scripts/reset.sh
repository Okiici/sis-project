#!/usr/bin/env bash
set -euo pipefail

on_error() {
    local code=$?
    echo "[HATA] reset.sh satır $1 (kod: ${code})" >&2
    exit "${code}"
}
trap 'on_error "${LINENO}"' ERR

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
# shellcheck disable=SC1091
[[ -f "${ROOT_DIR}/.env" ]] && source "${ROOT_DIR}/.env"

DOCKER_VOLUME="${DOCKER_VOLUME:-sis-pgdata}"

"${ROOT_DIR}/scripts/stop.sh"

if docker volume inspect "${DOCKER_VOLUME}" >/dev/null 2>&1; then
    docker volume rm "${DOCKER_VOLUME}" >/dev/null
    echo "[OK] Volume silindi: ${DOCKER_VOLUME}"
else
    echo "[BILGI] Volume yok: ${DOCKER_VOLUME}"
fi

echo "[BASARILI] Sistem ve veritabanı verileri sıfırlandı."
