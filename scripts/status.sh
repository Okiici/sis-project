#!/usr/bin/env bash
set -euo pipefail

on_error() {
    local code=$?
    echo "[HATA] status.sh satır $1 (kod: ${code})" >&2
    exit "${code}"
}
trap 'on_error "${LINENO}"' ERR

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
# shellcheck disable=SC1091
[[ -f "${ROOT_DIR}/.env" ]] && source "${ROOT_DIR}/.env"

POSTGRES_DB="${POSTGRES_DB:-sis_db}"
POSTGRES_USER="${POSTGRES_USER:-sis_user}"
DOCKER_NETWORK="${DOCKER_NETWORK:-sis-net}"
DOCKER_VOLUME="${DOCKER_VOLUME:-sis-pgdata}"
DB_CONTAINER_NAME="${DB_CONTAINER_NAME:-sis-postgres}"
APP_CONTAINER_NAME="${APP_CONTAINER_NAME:-sis-app}"
APP_IMAGE_NAME="${APP_IMAGE_NAME:-sis-project-app}"

echo "=== KONTEYNERLER ==="
for c in "${DB_CONTAINER_NAME}" "${APP_CONTAINER_NAME}"; do
    if docker ps -a --format '{{.Names}}' | grep -qx "${c}"; then
        docker ps -a --filter "name=^/${c}$" --format "  - {{.Names}}: {{.Status}}"
    else
        echo "  - ${c}: YOK"
    fi
done

echo "=== VERITABANI ==="
if docker ps --format '{{.Names}}' | grep -qx "${DB_CONTAINER_NAME}" \
   && docker exec "${DB_CONTAINER_NAME}" pg_isready -U "${POSTGRES_USER}" -d "${POSTGRES_DB}" >/dev/null 2>&1; then
    echo "  - PostgreSQL: HAZIR"
else
    echo "  - PostgreSQL: HAZIR DEGIL / CALISMIYOR"
fi

echo "=== AG VE VOLUME ==="
docker network inspect "${DOCKER_NETWORK}" >/dev/null 2>&1 && echo "  - Network (${DOCKER_NETWORK}): MEVCUT" || echo "  - Network (${DOCKER_NETWORK}): YOK"
docker volume inspect "${DOCKER_VOLUME}" >/dev/null 2>&1 && echo "  - Volume (${DOCKER_VOLUME}): MEVCUT" || echo "  - Volume (${DOCKER_VOLUME}): YOK"

echo "=== IMAJLAR ==="
docker images "${APP_IMAGE_NAME}" --format "  - {{.Repository}}:{{.Tag}} ({{.Size}})" || true
