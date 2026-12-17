# En az CMake 3.16 sürümü gerekli
cmake_minimum_required(VERSION 3.16)

# Proje adı ve kullanılacak dil (C++)
project(StudentInformationSystem LANGUAGES CXX)

# C++17 standardını zorunlu kılıyoruz
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Derleme sırasında olası hataları erken görmek için uyarıları açıyoruz
add_compile_options(-Wall -Wextra)

# PostgreSQL C++ kütüphanesini (libpqxx) sistemde buluyoruz
find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED libpqxx)

# Çekirdek kütüphane: Logger, Validator ve Database katmanı
add_library(sis_core
    src/Logger.cpp
    src/Validator.cpp
    src/Database.cpp
)

# Header klasörlerini ve libpqxx başlık dosyalarını kütüphaneye tanıtıyoruz
target_include_directories(sis_core PUBLIC include ${PQXX_INCLUDE_DIRS})

# libpqxx ve libpq kütüphanelerini bağlıyoruz
target_link_libraries(sis_core PUBLIC ${PQXX_LIBRARIES})

# Ana çalıştırılabilir CLI uygulaması (sis_app)
add_executable(sis_app src/main.cpp)
target_link_libraries(sis_app PRIVATE sis_core)

# CTest altyapısını açıyoruz ve test uygulamasını (test_sis) ekliyoruz
enable_testing()
add_executable(test_sis tests/test_main.cpp)
target_link_libraries(test_sis PRIVATE sis_core)
add_test(NAME sis_tests COMMAND test_sis)
