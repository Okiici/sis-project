#!/usr/bin/env bash
set -euo pipefail

on_error() {
    local code=$?
    echo "[HATA] stop.sh satır $1 (kod: ${code})" >&2
    exit "${code}"
}
trap 'on_error "${LINENO}"' ERR

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
# shellcheck disable=SC1091
[[ -f "${ROOT_DIR}/.env" ]] && source "${ROOT_DIR}/.env"

DOCKER_NETWORK="${DOCKER_NETWORK:-sis-net}"
DB_CONTAINER_NAME="${DB_CONTAINER_NAME:-sis-postgres}"
APP_CONTAINER_NAME="${APP_CONTAINER_NAME:-sis-app}"

for c in "${APP_CONTAINER_NAME}" "${DB_CONTAINER_NAME}"; do
    if docker ps -a --format '{{.Names}}' | grep -qx "${c}"; then
        docker rm -f "${c}" >/dev/null
        echo "[OK] Konteyner kaldırıldı: ${c}"
    else
        echo "[BILGI] Konteyner yok: ${c}"
    fi
done

if docker network inspect "${DOCKER_NETWORK}" >/dev/null 2>&1; then
    docker network rm "${DOCKER_NETWORK}" >/dev/null
    echo "[OK] Ağ kaldırıldı: ${DOCKER_NETWORK}"
else
    echo "[BILGI] Ağ yok: ${DOCKER_NETWORK}"
fi

echo "[BASARILI] Sistem durduruldu (volume korundu)."
