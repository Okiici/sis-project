#include "Database.hpp"
#include "Logger.hpp"
#include "Student.hpp"
#include "Validator.hpp"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>

// Toplam geçen ve kalan test sayılarını takip eden sayaçlar
static int passedTests = 0;
static int failedTests = 0;

// Her bir testi çalıştırıp sonucunu ekrana yazan yardımcı fonksiyon
void check(bool condition, const std::string& testName) {
    if (condition) {
        std::cout << "[PASS] " << testName << "\n";
        passedTests++;
    } else {
        std::cerr << "[FAIL] " << testName << "\n";
        failedTests++;
    }
}

// ---------- 1. BİRİM TESTLERİ (UNIT TESTS - Veritabanı gerektirmez) ----------

void runUnitTests() {
    std::cout << "=== Birim Testleri (Unit Tests) Basliyor ===\n";

    // Test 1: Baş ve sondaki boşlukları temizleme
    check(Validator::trim("   Oktay Uysal   ") == "Oktay Uysal", "Validator::trim bosluklari temizler");

    // Test 2: Geçerli ad ve soyad kontrolü
    check(Validator::isValidName("Oktay") && Validator::isValidName("Uysal"), "Validator::isValidName gecerli isimleri kabul eder");

    // Test 3: Rakam içeren veya çok kısa isimleri reddetme
    check(!Validator::isValidName("A") && !Validator::isValidName("Oktay123"), "Validator::isValidName hatali isimleri reddeder");

    // Test 4: Geçerli e-posta kontrolü
    check(Validator::isValidEmail("oktay.uysal@stu.fbu.edu.tr"), "Validator::isValidEmail gecerli e-postayi kabul eder");

    // Test 5: Hatalı e-posta biçimlerini reddetme
    check(!Validator::isValidEmail("oktay.fbu.edu.tr") &&
          !Validator::isValidEmail("oktay@@fbu.edu.tr") &&
          !Validator::isValidEmail("oktay@fbu"),
          "Validator::isValidEmail hatali e-postalari reddeder");

    // Test 6: Bölüm adı kontrolü
    check(Validator::isValidDepartment("Computer Engineering") &&
          !Validator::isValidDepartment("X"),
          "Validator::isValidDepartment bolum adini dogru kontrol eder");

    // Test 7: GPA sınır değer kontrolü (0.00 - 4.00)
    check(Validator::isValidGpa(0.0) &&
          Validator::isValidGpa(3.45) &&
          Validator::isValidGpa(4.0) &&
          !Validator::isValidGpa(-0.1) &&
          !Validator::isValidGpa(4.01),
          "Validator::isValidGpa 0.0-4.0 araligini kontrol eder");

    // Test 8: Öğrenci ID pozitiflik kontrolü
    check(Validator::isValidId(1) && !Validator::isValidId(0) && !Validator::isValidId(-5),
          "Validator::isValidId sadece pozitif ID kabul eder");

    // Test 9: Tüm öğrenci nesnesini tek seferde doğrulama
    Student validStudent{0, "Oktay", "Uysal", "oktay.uysal@okul.mail", "Yazilim Muh", 3.20};
    Student invalidStudent{0, "Oktay", "Uysal", "bozuk-mail", "Yazilim Muh", 3.20};
    std::string errMsg;
    check(Validator::validateStudent(validStudent, errMsg) && errMsg.empty() &&
          !Validator::validateStudent(invalidStudent, errMsg) && !errMsg.empty(),
          "Validator::validateStudent gecerli ve hatali ogrenciyi ayirir");

    // Test 10: Logger sınıfının dosyaya log satırı yazabilmesi
    std::string tempLog = "/tmp/sis_unit_test.log";
    std::remove(tempLog.c_str()); // Önceki testten kalma dosya varsa sil
    Logger::setLogFile(tempLog);
    Logger::info("Birim testi log mesaji");

    std::ifstream logFile(tempLog);
    std::string line;
    bool hasLogLine = false;
    while (std::getline(logFile, line)) {
        if (line.find("Birim testi log mesaji") != std::string::npos) {
            hasLogLine = true;
            break;
        }
    }
    logFile.close();
    std::remove(tempLog.c_str());
    check(hasLogLine, "Logger::info dosyaya tarihli log satiri yazar");
}

// ---------- 2. ENTEGRASYON TESTLERİ (PostgreSQL açıkken çalışır) ----------

void runIntegrationTests() {
    std::cout << "\n=== Entegrasyon Testleri (PostgreSQL) Basliyor ===\n";

    std::string connStr = Database::buildConnectionStringFromEnv();
    Database db(connStr);

    // Test 11: Veritabanı bağlantısı ve tablo şeması oluşturma
    bool connected = db.testConnection() && db.initSchema();
    check(connected, "Database::testConnection ve initSchema basarili");
    if (!connected) {
        return; // Bağlantı yoksa sonraki veritabanı testlerini çalıştırma
    }

    // Test 12: Ekleme, okuma, güncelleme ve silme (tam CRUD döngüsü)
    Student s{0, "Test", "Ogrenci", "crud.test.student@okul.mail", "Bilgisayar Muh", 3.10};
    int newId = db.addStudent(s);
    bool added = (newId > 0);

    auto fetched = db.getStudentById(newId);
    bool readOk = fetched.has_value() && fetched->email == s.email;

    bool updated = false;
    if (readOk) {
        Student u = fetched.value();
        u.gpa = 3.85;
        updated = db.updateStudent(u);
    }

    auto fetchedAfterUpdate = db.getStudentById(newId);
    bool updateVerified = fetchedAfterUpdate.has_value() && fetchedAfterUpdate->gpa > 3.80;

    bool deleted = db.deleteStudent(newId);
    bool deleteVerified = !db.getStudentById(newId).has_value();

    check(added && readOk && updated && updateVerified && deleted && deleteVerified,
          "Database CRUD dongusu (add, get, update, delete) eksiksiz calisir");

    // Test 13: Aynı e-posta ile ikinci kayıt engellenmeli (UNIQUE kısıtı)
    Student dup1{0, "Ayse", "Demir", "unique.test@okul.mail", "Matematik", 3.00};
    int id1 = db.addStudent(dup1);
    int id2 = db.addStudent(dup1); // Aynı e-posta tekrar ekleniyor, -1 dönmeli
    if (id1 > 0) {
        db.deleteStudent(id1);
    }
    check(id1 > 0 && id2 == -1, "Database ayni e-posta ile mukerrer kaydi engeller");

    // Test 14: Atomik Transaction Rollback testi
    // İkinci öğrencinin e-postası birincisiyle aynı olduğu için hata çıkar;
    // rollback doğru çalışıyorsa birinci öğrenci de veritabanında kalmamalıdır.
    Student t1{0, "Birinci", "Kisi", "rollback.test@okul.mail", "Bilgisayar", 2.90};
    Student t2{0, "Ikinci", "Kisi", "rollback.test@okul.mail", "Bilgisayar", 3.40};
    bool atomicResult = db.addTwoStudentsAtomic(t1, t2);

    bool foundAfterRollback = false;
    for (const auto& item : db.listStudents()) {
        if (item.email == "rollback.test@okul.mail") {
            foundAfterRollback = true;
            db.deleteStudent(item.id); // Beklenmedik şekilde kaldıysa temizle
        }
    }
    check(!atomicResult && !foundAfterRollback,
          "Database transaction hata durumunda ROLLBACK yapar ve yarim veri birakmaz");
}

int main() {
    runUnitTests();

    // RUN_DB_TESTS=1 ortam değişkeni ayarlıysa PostgreSQL entegrasyon testlerini de çalıştır
    const char* runDbEnv = std::getenv("RUN_DB_TESTS");
    if (runDbEnv != nullptr && std::string(runDbEnv) == "1") {
        runIntegrationTests();
    } else {
        std::cout << "\n[INFO] Entegrasyon testleri atlandi (calistirmak icin RUN_DB_TESTS=1 ayarlayin).\n";
    }

    std::cout << "\nToplam Sonuc -> Gecen: " << passedTests << ", Kalan: " << failedTests << "\n";
    return (failedTests == 0) ? 0 : 1;
}
