#!/usr/bin/env bash
set -euo pipefail

on_error() {
    local code=$?
    echo "[HATA] start.sh satır $1 (kod:${code})" >&2
    exit "${code}"
}
trap 'on_error "${LINENO}"' ERR

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

if [[ ! -f "${ROOT_DIR}/.env" ]]; then
    cp "${ROOT_DIR}/.env.example" "${ROOT_DIR}/.env"
    echo "[BILGI] .env oluşturuldu."
fi

# shellcheck disable=SC1091
source "${ROOT_DIR}/.env"

POSTGRES_DB="${POSTGRES_DB:-sis_db}"
POSTGRES_USER="${POSTGRES_USER:-sis_user}"
POSTGRES_PASSWORD="${POSTGRES_PASSWORD:-change_me_local}"
POSTGRES_PORT="${POSTGRES_PORT:-5432}"
DOCKER_NETWORK="${DOCKER_NETWORK:-sis-net}"
DOCKER_VOLUME="${DOCKER_VOLUME:-sis-pgdata}"
DB_CONTAINER_NAME="${DB_CONTAINER_NAME:-sis-postgres}"
APP_CONTAINER_NAME="${APP_CONTAINER_NAME:-sis-app}"
APP_IMAGE_NAME="${APP_IMAGE_NAME:-sis-project-app}"
APP_IMAGE_TAG="${APP_IMAGE_TAG:-v1.0}"
FULL_IMAGE="${APP_IMAGE_NAME}:${APP_IMAGE_TAG}"

docker info >/dev/null 2>&1 || { echo "[HATA] Docker erişilemiyor." >&2; exit 1; }

if ! docker network inspect "${DOCKER_NETWORK}" >/dev/null 2>&1; then
    docker network create "${DOCKER_NETWORK}" >/dev/null
    echo "[OK] Ağ oluşturuldu: ${DOCKER_NETWORK}"
else
    echo "[OK] Ağ mevcut: ${DOCKER_NETWORK}"
fi

if ! docker volume inspect "${DOCKER_VOLUME}" >/dev/null 2>&1; then
    docker volume create "${DOCKER_VOLUME}" >/dev/null
    echo "[OK] Volume oluşturuldu: ${DOCKER_VOLUME}"
else
    echo "[OK] Volume mevcut: ${DOCKER_VOLUME}"
fi

if docker ps --format '{{.Names}}' | grep -qx "${DB_CONTAINER_NAME}"; then
    echo "[OK] PostgreSQL çalışıyor: ${DB_CONTAINER_NAME}"
elif docker ps -a --format '{{.Names}}' | grep -qx "${DB_CONTAINER_NAME}"; then
    docker start "${DB_CONTAINER_NAME}" >/dev/null
    echo "[OK] PostgreSQL yeniden başlatıldı: ${DB_CONTAINER_NAME}"
else
    docker run -d --name "${DB_CONTAINER_NAME}" --network "${DOCKER_NETWORK}" \
        -e POSTGRES_DB="${POSTGRES_DB}" \
        -e POSTGRES_USER="${POSTGRES_USER}" \
        -e POSTGRES_PASSWORD="${POSTGRES_PASSWORD}" \
        -e PGDATA="/var/lib/postgresql/data/pgdata" \
        -v "${DOCKER_VOLUME}:/var/lib/postgresql/data" \
        postgres:latest >/dev/null
    echo "[OK] PostgreSQL başlatıldı: ${DB_CONTAINER_NAME}"
fi

echo "[BILGI] PostgreSQL hazır olması bekleniyor..."
READY=0
for _ in $(seq 1 30); do
    if docker exec "${DB_CONTAINER_NAME}" pg_isready -U "${POSTGRES_USER}" -d "${POSTGRES_DB}" >/dev/null 2>&1; then
        READY=1
        break
    fi
    sleep 2
done
[[ "${READY}" -eq 1 ]] || { echo "[HATA] PostgreSQL hazır olmadı." >&2; exit 1; }
echo "[OK] PostgreSQL hazır."

docker build -t "${FULL_IMAGE}" -t "${APP_IMAGE_NAME}:latest" "${ROOT_DIR}"

docker run --rm --network "${DOCKER_NETWORK}" \
    -e POSTGRES_HOST="${DB_CONTAINER_NAME}" \
    -e POSTGRES_PORT="${POSTGRES_PORT}" \
    -e POSTGRES_DB="${POSTGRES_DB}" \
    -e POSTGRES_USER="${POSTGRES_USER}" \
    -e POSTGRES_PASSWORD="${POSTGRES_PASSWORD}" \
    "${FULL_IMAGE}" init-db

if ! docker ps --format '{{.Names}}' | grep -qx "${APP_CONTAINER_NAME}"; then
    docker rm -f "${APP_CONTAINER_NAME}" >/dev/null 2>&1 || true
    docker run -d --name "${APP_CONTAINER_NAME}" --network "${DOCKER_NETWORK}" \
        -e POSTGRES_HOST="${DB_CONTAINER_NAME}" \
        -e POSTGRES_PORT="${POSTGRES_PORT}" \
        -e POSTGRES_DB="${POSTGRES_DB}" \
        -e POSTGRES_USER="${POSTGRES_USER}" \
        -e POSTGRES_PASSWORD="${POSTGRES_PASSWORD}" \
        --entrypoint sleep "${FULL_IMAGE}" infinity >/dev/null
    echo "[OK] Uygulama konteyneri başlatıldı: ${APP_CONTAINER_NAME}"
else
    echo "[OK] Uygulama konteyneri çalışıyor: ${APP_CONTAINER_NAME}"
fi

echo "[BASARILI] Sistem hazır. Örnek: ./sis list"
