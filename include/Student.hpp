#ifndef STUDENT_HPP
#define STUDENT_HPP

#include <string>

// Tek bir öğrencinin temel bilgilerini tutan yapı (struct)
struct Student {
    int id = 0;                 // Veritabanındaki benzersiz öğrenci numarası (otomatik artar)
    std::string first_name;     // Öğrencinin adı
    std::string last_name;      // Öğrencinin soyadı
    std::string email;          // Öğrencinin e-posta adresi (veritabanında benzersiz olur)
    std::string department;     // Öğrencinin bölümü
    double gpa = 0.0;           // Not ortalaması (0.00 ile 4.00 arası)
};

#endif
