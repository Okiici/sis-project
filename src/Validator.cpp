#include "Validator.hpp"

#include <cctype>

namespace Validator {

std::string trim(const std::string& text) {
    // Baştaki boşlukları atla
    size_t start = 0;
    while (start < text.size() && std::isspace(static_cast<unsigned char>(text[start]))) {
        start++;
    }

    // Sondaki boşlukları atla
    size_t end = text.size();
    while (end > start && std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        end--;
    }

    return text.substr(start, end - start);
}

bool isValidName(const std::string& name) {
    std::string cleaned = trim(name);

    // İsim en az 2, en fazla 100 karakter olmalı
    if (cleaned.size() < 2 || cleaned.size() > 100) {
        return false;
    }

    // İsim veya soyisim içinde rakam olmamalı
    for (char c : cleaned) {
        if (std::isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }

    return true;
}

bool isValidEmail(const std::string& email) {
    std::string cleaned = trim(email);

    // Çok kısa veya çok uzun e-posta geçersizdir
    if (cleaned.size() < 5 || cleaned.size() > 150) {
        return false;
    }

    // E-posta içinde boşluk olamaz
    if (cleaned.find(' ') != std::string::npos) {
        return false;
    }

    // Tek bir '@' işareti bulunmalı ve başta veya sonda olmamalı
    size_t atPos = cleaned.find('@');
    if (atPos == std::string::npos || atPos == 0 || atPos == cleaned.size() - 1) {
        return false;
    }
    if (cleaned.find('@', atPos + 1) != std::string::npos) {
        return false;
    }

    // '@' işaretinden sonra en az bir nokta (.) olmalı ve nokta en sonda olmamalı
    size_t dotPos = cleaned.find('.', atPos + 1);
    if (dotPos == std::string::npos || dotPos == atPos + 1 || dotPos == cleaned.size() - 1) {
        return false;
    }

    return true;
}

bool isValidDepartment(const std::string& department) {
    std::string cleaned = trim(department);
    // Bölüm adı en az 2, en fazla 120 karakter olmalı
    return cleaned.size() >= 2 && cleaned.size() <= 120;
}

bool isValidGpa(double gpa) {
    // Not ortalaması 0.00 ile 4.00 aralığında olmalı
    return gpa >= 0.0 && gpa <= 4.0;
}

bool isValidId(int id) {
    // Veritabanı ID değeri 1 veya daha büyük olmalı
    return id > 0;
}

bool validateStudent(const Student& student, std::string& errorMessage) {
    if (!isValidName(student.first_name)) {
        errorMessage = "Invalid first name: must be 2-100 characters without digits.";
        return false;
    }
    if (!isValidName(student.last_name)) {
        errorMessage = "Invalid last name: must be 2-100 characters without digits.";
        return false;
    }
    if (!isValidEmail(student.email)) {
        errorMessage = "Invalid email format.";
        return false;
    }
    if (!isValidDepartment(student.department)) {
        errorMessage = "Invalid department: must be 2-120 characters.";
        return false;
    }
    if (!isValidGpa(student.gpa)) {
        errorMessage = "Invalid GPA: must be between 0.0 and 4.0.";
        return false;
    }

    errorMessage.clear();
    return true;
}

}
