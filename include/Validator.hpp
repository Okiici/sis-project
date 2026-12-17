#ifndef VALIDATOR_HPP
#define VALIDATOR_HPP

#include "Student.hpp"
#include <string>

// Kullanıcıdan gelen verileri veritabanına gitmeden önce kontrol eden fonksiyonlar
namespace Validator {
    // Metnin başındaki ve sonundaki boşlukları temizler
    std::string trim(const std::string& text);

    // Ad veya soyad geçerli mi kontrol eder
    bool isValidName(const std::string& name);

    // E-posta biçimi geçerli mi kontrol eder
    bool isValidEmail(const std::string& email);

    // Bölüm adı geçerli mi kontrol eder
    bool isValidDepartment(const std::string& department);

    // Not ortalaması 0.00 ile 4.00 arasında mı kontrol eder
    bool isValidGpa(double gpa);

    // Öğrenci ID değeri pozitif bir sayı mı kontrol eder
    bool isValidId(int id);

    // Öğrencinin tüm alanlarını tek seferde kontrol eder, hata varsa errorMessage içine yazar
    bool validateStudent(const Student& student, std::string& errorMessage);
}

#endif
