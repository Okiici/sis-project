#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <string>

// Program içindeki bilgi, uyarı ve hata mesajlarını kaydeden basit log sınıfı
class Logger {
public:
    // Log dosyasının yolunu değiştirmek için (örneğin testlerde ayrı dosya kullanmak için)
    static void setLogFile(const std::string& path);

    // Farklı önem seviyelerinde log yazan fonksiyonlar
    static void info(const std::string& message);
    static void warning(const std::string& message);
    static void error(const std::string& message);

private:
    static std::string logFilePath; // Logların yazılacağı dosya adı

    // O anki tarih ve saati "YYYY-AA-GG SS:DD:SS" biçiminde döndürür
    static std::string getCurrentTime();

    // Ortak log yazma işlemini yapan yardımcı fonksiyon
    static void writeLog(const std::string& level, const std::string& message, bool printToStderr);
};

#endif
