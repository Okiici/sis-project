#include "Database.hpp"
#include "Logger.hpp"

#include <cstdlib>
#include <pqxx/pqxx>

Database::Database(const std::string& connectionString) : connStr(connectionString) {}

// Ortam değişkeni varsa değerini, yoksa varsayılan değeri döndüren küçük yardımcı fonksiyon
static std::string getEnvOrDefault(const char* name, const std::string& defaultValue) {
    const char* value = std::getenv(name);
    if (value == nullptr || std::string(value).empty()) {
        return defaultValue;
    }
    return std::string(value);
}

std::string Database::buildConnectionStringFromEnv() {
    std::string host = getEnvOrDefault("POSTGRES_HOST", "localhost");
    std::string port = getEnvOrDefault("POSTGRES_PORT", "5432");
    std::string db   = getEnvOrDefault("POSTGRES_DB", "sis_db");
    std::string user = getEnvOrDefault("POSTGRES_USER", "sis_user");
    std::string pass = getEnvOrDefault("POSTGRES_PASSWORD", "change_me_local");

    return "host=" + host +
           " port=" + port +
           " dbname=" + db +
           " user=" + user +
           " password=" + pass;
}

bool Database::testConnection() {
    try {
        pqxx::connection conn(connStr);
        if (conn.is_open()) {
            Logger::info("Veritabanı bağlantısı başarılı: " + std::string(conn.dbname()));
            return true;
        }
        Logger::error("Veritabanı bağlantısı açılamadı.");
        return false;
    } catch (const std::exception& e) {
        Logger::error(std::string("Veritabanı bağlantı hatası: ") + e.what());
        return false;
    }
}

bool Database::initSchema() {
    try {
        pqxx::connection conn(connStr);
        // pqxx::work otomatik olarak bir SQL transaction (BEGIN) başlatır
        pqxx::work txn(conn);

        txn.exec(
            "CREATE TABLE IF NOT EXISTS students ("
            "  id SERIAL PRIMARY KEY,"
            "  first_name VARCHAR(100) NOT NULL,"
            "  last_name VARCHAR(100) NOT NULL,"
            "  email VARCHAR(150) UNIQUE NOT NULL,"
            "  department VARCHAR(120) NOT NULL,"
            "  gpa NUMERIC(3,2) NOT NULL CHECK (gpa >= 0.0 AND gpa <= 4.0)"
            ");"
        );

        // İşlemi kalıcı hale getiriyoruz (COMMIT)
        txn.commit();
        Logger::info("Veritabanı tablo şeması (students) hazır.");
        return true;
    } catch (const std::exception& e) {
        Logger::error(std::string("Şema oluşturma hatası: ") + e.what());
        return false;
    }
}

int Database::addStudent(const Student& student) {
    try {
        pqxx::connection conn(connStr);
        pqxx::work txn(conn);

        // Parametreli sorgu ($1..$5) kullanarak SQL Injection riskini önlüyoruz
        pqxx::result res = txn.exec_params(
            "INSERT INTO students (first_name, last_name, email, department, gpa) "
            "VALUES ($1, $2, $3, $4, $5) RETURNING id;",
            student.first_name,
            student.last_name,
            student.email,
            student.department,
            student.gpa
        );

        txn.commit();

        int newId = res[0][0].as<int>();
        Logger::info("Yeni öğrenci eklendi. ID=" + std::to_string(newId) + ", Email=" + student.email);
        return newId;
    } catch (const std::exception& e) {
        // Hata olursa pqxx::work yok edilirken otomatik ROLLBACK yapar
        Logger::error(std::string("Öğrenci ekleme hatası: ") + e.what());
        return -1;
    }
}

std::vector<Student> Database::listStudents() {
    std::vector<Student> students;
    try {
        pqxx::connection conn(connStr);
        // Sadece okuma yapacağımız için read_transaction kullanabiliriz
        pqxx::read_transaction txn(conn);

        pqxx::result res = txn.exec(
            "SELECT id, first_name, last_name, email, department, gpa "
            "FROM students ORDER BY id ASC;"
        );

        for (const auto& row : res) {
            Student s;
            s.id         = row["id"].as<int>();
            s.first_name = row["first_name"].as<std::string>();
            s.last_name  = row["last_name"].as<std::string>();
            s.email      = row["email"].as<std::string>();
            s.department = row["department"].as<std::string>();
            s.gpa        = row["gpa"].as<double>();
            students.push_back(s);
        }

        Logger::info("Öğrenci listesi çekildi. Toplam kayıt: " + std::to_string(students.size()));
    } catch (const std::exception& e) {
        Logger::error(std::string("Öğrenci listeleme hatası: ") + e.what());
    }
    return students;
}

std::optional<Student> Database::getStudentById(int id) {
    try {
        pqxx::connection conn(connStr);
        pqxx::read_transaction txn(conn);

        pqxx::result res = txn.exec_params(
            "SELECT id, first_name, last_name, email, department, gpa "
            "FROM students WHERE id = $1;",
            id
        );

        if (res.empty()) {
            return std::nullopt;
        }

        Student s;
        s.id         = res[0]["id"].as<int>();
        s.first_name = res[0]["first_name"].as<std::string>();
        s.last_name  = res[0]["last_name"].as<std::string>();
        s.email      = res[0]["email"].as<std::string>();
        s.department = res[0]["department"].as<std::string>();
        s.gpa        = res[0]["gpa"].as<double>();
        return s;
    } catch (const std::exception& e) {
        Logger::error(std::string("Öğrenci arama hatası: ") + e.what());
        return std::nullopt;
    }
}

bool Database::updateStudent(const Student& student) {
    try {
        pqxx::connection conn(connStr);
        pqxx::work txn(conn);

        pqxx::result res = txn.exec_params(
            "UPDATE students "
            "SET first_name = $1, last_name = $2, email = $3, department = $4, gpa = $5 "
            "WHERE id = $6;",
            student.first_name,
            student.last_name,
            student.email,
            student.department,
            student.gpa,
            student.id
        );

        txn.commit();

        if (res.affected_rows() == 0) {
            Logger::warning("Güncellenecek öğrenci bulunamadı. ID=" + std::to_string(student.id));
            return false;
        }

        Logger::info("Öğrenci güncellendi. ID=" + std::to_string(student.id));
        return true;
    } catch (const std::exception& e) {
        Logger::error(std::string("Öğrenci güncelleme hatası: ") + e.what());
        return false;
    }
}

bool Database::deleteStudent(int id) {
    try {
        pqxx::connection conn(connStr);
        pqxx::work txn(conn);

        pqxx::result res = txn.exec_params(
            "DELETE FROM students WHERE id = $1;",
            id
        );

        txn.commit();

        if (res.affected_rows() == 0) {
            Logger::warning("Silinecek öğrenci bulunamadı. ID=" + std::to_string(id));
            return false;
        }

        Logger::info("Öğrenci silindi. ID=" + std::to_string(id));
        return true;
    } catch (const std::exception& e) {
        Logger::error(std::string("Öğrenci silme hatası: ") + e.what());
        return false;
    }
}

bool Database::addTwoStudentsAtomic(const Student& first, const Student& second) {
    try {
        pqxx::connection conn(connStr);
        pqxx::work txn(conn);

        // 1. öğrenciyi ekle
        txn.exec_params(
            "INSERT INTO students (first_name, last_name, email, department, gpa) "
            "VALUES ($1, $2, $3, $4, $5);",
            first.first_name, first.last_name, first.email, first.department, first.gpa
        );

        // 2. öğrenciyi ekle (hata çıkarsa catch bloğuna düşer ve 1. öğrenci de iptal olur)
        txn.exec_params(
            "INSERT INTO students (first_name, last_name, email, department, gpa) "
            "VALUES ($1, $2, $3, $4, $5);",
            second.first_name, second.last_name, second.email, second.department, second.gpa
        );

        // Her iki ekleme de başarılıysa işlemi onayla (COMMIT)
        txn.commit();
        Logger::info("İki öğrenci atomik transaction ile başarıyla eklendi.");
        return true;
    } catch (const std::exception& e) {
        // pqxx::work kapsamdan çıkarken commit çağrılmadığı için otomatik ROLLBACK yapar
        Logger::warning(std::string("Atomik işlem başarısız, tüm değişiklikler geri alındı (rollback): ") + e.what());
        return false;
    }
}
