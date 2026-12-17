# En az CMake 3.16 sürümü gerekli
cmake_minimum_required(VERSION 3.16)

# Proje adı ve kullanılacak dil (C++)
project(StudentInformationSystem LANGUAGES CXX)

# C++17 standardını zorunlu kılıyoruz
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Derleme sırasında olası hataları erken görmek için uyarıları açıyoruz
add_compile_options(-Wall -Wextra)

# Ortak kullanılan çekirdek sınıfları (Logger, Validator) tek kütüphanede topluyoruz
add_library(sis_core
    src/Logger.cpp
    src/Validator.cpp
)

# Header (.hpp) dosyalarının bulunduğu klasörü kütüphaneye tanıtıyoruz
target_include_directories(sis_core PUBLIC include)
