#!/usr/bin/env bash
set -euo pipefail

on_error() {
    local code=$?
    echo "[HATA] push.sh satır $1 (kod: ${code})" >&2
    exit "${code}"
}
trap 'on_error "${LINENO}"' ERR

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
# shellcheck disable=SC1091
[[ -f "${ROOT_DIR}/.env" ]] && source "${ROOT_DIR}/.env"

DOCKERHUB_USERNAME="${1:-${DOCKERHUB_USERNAME:-}}"
APP_IMAGE_NAME="${APP_IMAGE_NAME:-sis-project-app}"
APP_IMAGE_TAG="${APP_IMAGE_TAG:-v1.0}"

if [[ -z "${DOCKERHUB_USERNAME}" || "${DOCKERHUB_USERNAME}" == "your_dockerhub_username" ]]; then
    echo "[HATA] Kullanım: ./scripts/push.sh <dockerhub-kullanici-adi>" >&2
    exit 1
fi

LOCAL_IMAGE="${APP_IMAGE_NAME}:${APP_IMAGE_TAG}"
REMOTE_VER="${DOCKERHUB_USERNAME}/${APP_IMAGE_NAME}:${APP_IMAGE_TAG}"
REMOTE_LAT="${DOCKERHUB_USERNAME}/${APP_IMAGE_NAME}:latest"

docker build -t "${LOCAL_IMAGE}" "${ROOT_DIR}"
docker tag "${LOCAL_IMAGE}" "${REMOTE_VER}"
docker tag "${LOCAL_IMAGE}" "${REMOTE_LAT}"
docker push "${REMOTE_VER}"
docker push "${REMOTE_LAT}"

echo "[BASARILI] Push edildi: ${REMOTE_VER} ve ${REMOTE_LAT}"
