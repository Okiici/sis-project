# --- 1. Aşama (Builder): C++ kodlarını derleyen geçici ortam ---
FROM ubuntu:24.04 AS builder

# Etkileşimli kurulum sorularını kapatıyoruz
ENV DEBIAN_FRONTEND=noninteractive

# Derleme için gerekli araçları ve libpqxx geliştirme paketini kuruyoruz
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    cmake \
    pkg-config \
    libpqxx-dev \
    libpq-dev \
    && rm -rf /var/lib/apt/lists/*

# Çalışma klasörünü belirleyip proje kaynak dosyalarını kopyalıyoruz
WORKDIR /app
COPY CMakeLists.txt ./
COPY include/ ./include/
COPY src/ ./src/
COPY tests/ ./tests/

# CMake ile projeyi derliyoruz (sis_app ve test_sis üretilir)
RUN cmake -S . -B build && cmake --build build

# --- 2. Aşama (Runtime): Sadece çalıştırılabilir dosyaları içeren hafif imaj ---
FROM ubuntu:24.04 AS runtime

ENV DEBIAN_FRONTEND=noninteractive

# Sadece çalışma zamanında (runtime) gereken libpqxx ve libpq kütüphanelerini kuruyoruz
RUN apt-get update && apt-get install -y --no-install-recommends \
    libpqxx-7.8 \
    libpq5 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# İlk aşamada derlenen uygulamaları ve test aracını kopyalıyoruz
COPY --from=builder /app/build/sis_app /usr/local/bin/sis_app
COPY --from=builder /app/build/test_sis /usr/local/bin/test_sis

# Konteyner çalıştırıldığında varsayılan olarak sis_app başlar
ENTRYPOINT ["sis_app"]
CMD ["help"]
