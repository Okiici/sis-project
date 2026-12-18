# Kurulum Rehberi (INSTALL)

Bu doküman, Öğrenci Bilgi Sistemi (SIS) projesinin Ubuntu ortamında Docker ve Bash betikleri ile kurulumunu açıklar.

## 1. Gereksinimler
- Ubuntu 22.04 / 24.04 LTS
- Docker Engine 24.0+ (Docker Compose kullanılmaz)
- Bash 5.0+
- Opsiyonel yerel derleme için: `build-essential`, `cmake`, `g++`, `pkg-config`, `libpqxx-dev`, `libpq-dev`, `shellcheck`

## 2. Gerekli Paketlerin Kurulumu
~~~bash
sudo apt update
sudo apt install -y build-essential cmake g++ pkg-config libpqxx-dev libpq-dev shellcheck git docker.io
sudo systemctl enable --now docker
sudo usermod -aG docker "$USER"
newgrp docker
~~~

## 3. Depoyu Klonlama ve Başlatma
~~~bash
git clone [https://github.com/Okiici/sis-project.git](https://github.com/Okiici/sis-project.git)
cd sis-project
cp .env.example .env
chmod +x sis scripts/*.sh
./scripts/start.sh
~~~

`start.sh` idempotent çalışır; `sis-net` ağını, `sis-pgdata` volume'unu, `postgres:latest` konteynerini (`pg_isready` kontrollü) ve C++ uygulama konteynerini başlatır.

## 4. Kurulum Doğrulaması
~~~bash
./scripts/status.sh
./sis test
shellcheck scripts/*.sh sis
~~~
