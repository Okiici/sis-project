#ifndef DATABASE_HPP
#define DATABASE_HPP

#include "Student.hpp"
#include <optional>
#include <string>
#include <vector>

// PostgreSQL veritabanı bağlantısını ve tüm öğrenci (CRUD) işlemlerini yöneten sınıf
class Database {
public:
    // Bağlantı metnini (connection string) alarak nesneyi hazırlar
    explicit Database(const std::string& connectionString);

    // Ortam değişkenlerinden (POSTGRES_HOST, POSTGRES_DB vb.) bağlantı metni üretir
    static std::string buildConnectionStringFromEnv();

    // Veritabanı bağlantısının çalışıp çalışmadığını test eder
    bool testConnection();

    // students tablosu yoksa oluşturur (varsa dokunmaz)
    bool initSchema();

    // Yeni öğrenci ekler; başarılıysa veritabanının verdiği yeni ID'yi, hata olursa -1 döndürür
    int addStudent(const Student& student);

    // Tüm öğrencileri ID sırasına göre listeler
    std::vector<Student> listStudents();

    // Verilen ID'ye sahip tek bir öğrenciyi getirir (bulamazsa boş döner)
    std::optional<Student> getStudentById(int id);

    // Var olan bir öğrencinin bilgilerini günceller
    bool updateStudent(const Student& student);

    // Verilen ID'ye sahip öğrenciyi siler
    bool deleteStudent(int id);

    // Transaction (işlem bütünlüğü) örneği: İki öğrenciyi tek işlemde ekler.
    // İkinci öğrencide hata çıkarsa (örneğin aynı e-posta) ilk öğrenci de geri alınır (rollback).
    bool addTwoStudentsAtomic(const Student& first, const Student& second);

private:
    std::string connStr; // PostgreSQL bağlantı adresi
};

#endif
