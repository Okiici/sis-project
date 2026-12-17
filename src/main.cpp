#include "Database.hpp"
#include "Logger.hpp"
#include "Student.hpp"
#include "Validator.hpp"

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

// Kullanım kılavuzunu ekrana yazdırır
void printUsage() {
    std::cout << "Student Information System (SIS) - CLI\n"
              << "Usage:\n"
              << "  sis_app init-db\n"
              << "  sis_app add <first_name> <last_name> <email> <department> <gpa>\n"
              << "  sis_app list\n"
              << "  sis_app get <id>\n"
              << "  sis_app update <id> <first_name> <last_name> <email> <department> <gpa>\n"
              << "  sis_app delete <id>\n"
              << "  sis_app help\n";
}

// Metni güvenli şekilde tam sayıya (int) çevirir, geçersizse false döner
bool parseInt(const std::string& text, int& outValue) {
    try {
        size_t pos = 0;
        int val = std::stoi(text, &pos);
        // Metnin tamamı sayı değilse (örneğin "12abc") geçersiz say
        if (pos != text.size()) {
            return false;
        }
        outValue = val;
        return true;
    } catch (...) {
        return false;
    }
}

// Metni güvenli şekilde ondalıklı sayıya (double) çevirir, geçersizse false döner
bool parseDouble(const std::string& text, double& outValue) {
    try {
        size_t pos = 0;
        double val = std::stod(text, &pos);
        if (pos != text.size()) {
            return false;
        }
        outValue = val;
        return true;
    } catch (...) {
        return false;
    }
}

// Öğrenci listesini düzgün tablo halinde ekrana basar
void printStudentsTable(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students found.\n";
        return;
    }

    std::cout << std::left
              << std::setw(5)  << "ID"
              << std::setw(15) << "First Name"
              << std::setw(15) << "Last Name"
              << std::setw(28) << "Email"
              << std::setw(22) << "Department"
              << std::setw(6)  << "GPA" << "\n";
    std::cout << std::string(91, '-') << "\n";

    for (const auto& s : students) {
        std::cout << std::left
                  << std::setw(5)  << s.id
                  << std::setw(15) << s.first_name
                  << std::setw(15) << s.last_name
                  << std::setw(28) << s.email
                  << std::setw(22) << s.department
                  << std::fixed << std::setprecision(2) << s.gpa << "\n";
    }
}

int main(int argc, char* argv[]) {
    // Komut verilmediyse veya help istendiyse kullanım bilgisini göster
    if (argc < 2) {
        printUsage();
        return 1;
    }

    std::string command = argv[1];
    if (command == "help" || command == "--help" || command == "-h") {
        printUsage();
        return 0;
    }

    // Ortam değişkenlerinden veritabanı bağlantı bilgisini oluştur
    std::string connStr = Database::buildConnectionStringFromEnv();
    Database db(connStr);

    // 1) Veritabanı tablosunu başlatma komutu
    if (command == "init-db") {
        if (!db.initSchema()) {
            std::cerr << "Error: Failed to initialize database schema.\n";
            return 1;
        }
        std::cout << "Database schema initialized successfully.\n";
        return 0;
    }

    // Diğer tüm komutlar için önce tablonun hazır olduğundan emin ol
    if (!db.initSchema()) {
        std::cerr << "Error: Could not connect to database.\n";
        return 1;
    }

    // 2) Yeni öğrenci ekleme komutu
    if (command == "add") {
        if (argc != 7) {
            std::cerr << "Error: 'add' requires 5 arguments.\n";
            printUsage();
            return 1;
        }

        double gpa = 0.0;
        if (!parseDouble(argv[6], gpa)) {
            std::cerr << "Error: GPA must be a valid number.\n";
            return 1;
        }

        Student s;
        s.first_name = Validator::trim(argv[2]);
        s.last_name  = Validator::trim(argv[3]);
        s.email      = Validator::trim(argv[4]);
        s.department = Validator::trim(argv[5]);
        s.gpa        = gpa;

        // Veritabanına gitmeden önce alanları doğrula
        std::string err;
        if (!Validator::validateStudent(s, err)) {
            Logger::warning("Doğrulama hatası (add): " + err);
            std::cerr << "Validation error: " << err << "\n";
            return 1;
        }

        int newId = db.addStudent(s);
        if (newId < 0) {
            std::cerr << "Error: Could not add student (email may already exist).\n";
            return 1;
        }

        std::cout << "Student added successfully. ID: " << newId << "\n";
        return 0;
    }

    // 3) Tüm öğrencileri listeleme komutu
    if (command == "list") {
        std::vector<Student> students = db.listStudents();
        printStudentsTable(students);
        return 0;
    }

    // 4) ID ile tek öğrenci getirme komutu
    if (command == "get") {
        if (argc != 3) {
            std::cerr << "Error: 'get' requires 1 argument (<id>).\n";
            return 1;
        }

        int id = 0;
        if (!parseInt(argv[2], id) || !Validator::isValidId(id)) {
            std::cerr << "Error: Invalid student ID.\n";
            return 1;
        }

        auto student = db.getStudentById(id);
        if (!student.has_value()) {
            std::cerr << "Student not found with ID: " << id << "\n";
            return 1;
        }

        printStudentsTable({student.value()});
        return 0;
    }

    // 5) Öğrenci güncelleme komutu
    if (command == "update") {
        if (argc != 8) {
            std::cerr << "Error: 'update' requires 6 arguments.\n";
            printUsage();
            return 1;
        }

        int id = 0;
        double gpa = 0.0;
        if (!parseInt(argv[2], id) || !Validator::isValidId(id)) {
            std::cerr << "Error: Invalid student ID.\n";
            return 1;
        }
        if (!parseDouble(argv[7], gpa)) {
            std::cerr << "Error: GPA must be a valid number.\n";
            return 1;
        }

        Student s;
        s.id         = id;
        s.first_name = Validator::trim(argv[3]);
        s.last_name  = Validator::trim(argv[4]);
        s.email      = Validator::trim(argv[5]);
        s.department = Validator::trim(argv[6]);
        s.gpa        = gpa;

        std::string err;
        if (!Validator::validateStudent(s, err)) {
            Logger::warning("Doğrulama hatası (update): " + err);
            std::cerr << "Validation error: " << err << "\n";
            return 1;
        }

        if (!db.updateStudent(s)) {
            std::cerr << "Error: Could not update student with ID: " << id << "\n";
            return 1;
        }

        std::cout << "Student updated successfully. ID: " << id << "\n";
        return 0;
    }

    // 6) Öğrenci silme komutu
    if (command == "delete") {
        if (argc != 3) {
            std::cerr << "Error: 'delete' requires 1 argument (<id>).\n";
            return 1;
        }

        int id = 0;
        if (!parseInt(argv[2], id) || !Validator::isValidId(id)) {
            std::cerr << "Error: Invalid student ID.\n";
            return 1;
        }

        if (!db.deleteStudent(id)) {
            std::cerr << "Error: Student not found with ID: " << id << "\n";
            return 1;
        }

        std::cout << "Student deleted successfully. ID: " << id << "\n";
        return 0;
    }

    // Tanınmayan komut girildiyse
    std::cerr << "Unknown command: " << command << "\n";
    printUsage();
    return 1;
}
